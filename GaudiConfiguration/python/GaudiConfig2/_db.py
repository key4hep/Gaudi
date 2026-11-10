#####################################################################################
# (c) Copyright 1998-2026 CERN for the benefit of the LHCb and ATLAS collaborations #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                            #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################
# Classes and functions to work with Configurables Database
import copy
import logging
import os
import sys


class ConfDB2:
    def __init__(self):
        import shelve
        from pathlib import Path

        from GaudiPluginService.cpluginsvc import GAUDI_DEFAULT_PLUGIN_PATH

        self._dbs = {}
        ignored_files = set(os.environ.get("CONFIGURABLE_DB_IGNORE", "").split(","))
        loaded = set()
        for path in GAUDI_DEFAULT_PLUGIN_PATH:
            if not path or not os.path.isdir(path):
                continue
            dbfiles = [
                fabs
                for f in Path(path).glob("*.confdb2")
                if (fabs := f.absolute().as_posix()) not in ignored_files
                and fabs not in loaded
            ]
            dbfiles.sort()
            # Avoid loading same file twice (can happen if entries in search path point to same dir)
            loaded.update(dbfiles)
            for db in [shelve.open(f, "r") for f in dbfiles]:
                for key in db:
                    self._dbs.setdefault(key, db)

    def __getitem__(self, key):
        return self._dbs[key][key]

    def __contains__(self, key):
        return key in self._dbs

    def __iter__(self):
        return iter(self._dbs)


# allow overriding the low level DB access for testing
if "GAUDICONFIG2_DB" in os.environ:
    exec(
        "from {} import {} as _DB".format(*os.environ["GAUDICONFIG2_DB"].rsplit(".", 1))
    )
else:  # pragma no cover
    _DB = ConfDB2()


_TRANS_TABLE = str.maketrans("<>&*,: ().", "__rp__s___")


def _normalize_cpp_type_name(name):
    """
    Translate a C++ type name (with templates etc.) to Python identifier.
    """
    return name.replace(", ", ",").translate(_TRANS_TABLE)


def split_namespace(typename):
    """
    Split a C++ qualified namespace in the tuple (top_namespace, rest) starting
    searching the separator from pos.

    >>> split_namespace('std::chrono::time_point')
    ('std', 'chrono::time_point')
    """
    # find next namespace separator skipping template arguments
    tpos = typename.find("<")
    pos = typename.find("::")
    # '<' can appear only in a class name, if we find a '::'
    # earlier than a '<', then we got a namespace, else a class
    if pos > 0 and (tpos < 0 or pos < tpos):
        head = typename[:pos]
        tail = typename[pos + 2 :]
    else:
        head = None
        tail = typename
    return (head, tail)


class ConfigurablesDB:
    """
    Expose component records as a tree of namespace modules. By default the
    records are represented by Configurable classes.
    """

    def __init__(self, modulename, root=None, *, factory=None):
        """
        @param modulename: name of the module
        @param root: name of the root modules (that pointing to the root C++
                     namespace), None is equivalent to pass modulename as root
        @param factory: optional callable building a component from its database
                        record. The default builds a Configurable class.

        The callable receives the local component name as a positional argument,
        and __module__, __qualname__, __cpp_type__, and the database record as
        keyword arguments. Records include component kind, interfaces and
        documentation when declared, and a properties mapping. Each property
        record contains (cpp_type, default[, documentation[, semantics]]), as
        accepted by GaudiConfig2.Property, including explicit semantics overrides.
        Custom factories receive a deep copy of the record and may return arbitrary
        objects. Construction exceptions propagate and failed lookups are not
        cached.

        Results are constructed lazily and cached in this namespace view;
        separate views have separate caches. Use distinct module names for
        separate views, since each view registers itself in sys.modules.
        """
        if factory is not None and not callable(factory):
            raise TypeError("factory must be callable or None")
        self._copy_records = factory is not None
        if factory is None:
            from ._configurables import makeConfigurableClass

            self._factory = makeConfigurableClass
        else:
            self._factory = factory
        self._log = logging.getLogger(modulename)
        self._log.debug("initializing module %r (with root %r)", modulename, root)

        self.__name__ = modulename
        self.__loader__ = None
        self._root = root or modulename
        assert (not root) or modulename.startswith(
            root + "."
        ), "modulename should be (indirect submodule of root)"

        self._namespace = modulename[len(root) + 1 :].replace(".", "::") if root else ""
        self._log.debug("%r mapping namespace %r", modulename, self._namespace or "::")

        self._namespaces, self._classes = self._getEntries()
        self._alt_names = {}
        for cname in self._classes:
            alt_name = _normalize_cpp_type_name(cname)
            if alt_name != cname:
                self._alt_names[alt_name] = cname
            if " " in cname:  # allow matching of 'T<A, B>' a well as 'T<A,B>'
                self._alt_names[cname.replace(" ", "")] = cname
        self.__all__ = list(
            self._namespaces.union(self._classes).union(self._alt_names)
        )

        sys.modules[modulename] = self

        for submodule in self._namespaces:
            setattr(
                self,
                submodule,
                ConfigurablesDB(
                    ".".join([self.__name__, submodule]),
                    self._root,
                    factory=factory,
                ),
            )

    def _getEntries(self):
        """
        Extract from the Configurables DB the namespaces and classes names in
        the namespace this instance represents.
        """
        self._log.debug("getting list of entries under %r", self._namespace)
        prefix = self._namespace + "::" if self._namespace else ""
        prefix_len = len(prefix)

        namespaces = set()
        classes = set()
        for name in _DB:
            if name.startswith(prefix):
                head, tail = split_namespace(name[prefix_len:])
                if head:
                    namespaces.add(head)
                else:
                    classes.add(tail)

        self._log.debug(
            "found %d namespaces and %d classes", len(namespaces), len(classes)
        )
        return (namespaces, classes)

    def __getattr__(self, name):
        """
        Construct and cache component representations on demand.
        """
        if name in self._classes:
            fullname = "::".join([self._namespace, name]) if self._namespace else name
            record = _DB[fullname]
            # makeConfigurableClass reads records without mutating them;
            # custom factories receive detached records to protect the database.
            if self._copy_records:
                record = copy.deepcopy(record)

            self._log.debug("generating %r (%s)", name, fullname)
            entry = self._factory(
                name,
                __module__=self.__name__,
                __qualname__=name,
                __cpp_type__=fullname,
                **record,
            )
        elif name.replace(" ", "") in self._alt_names:
            entry = getattr(self, self._alt_names[name.replace(" ", "")])
        elif name == "__spec__":  # pragma no cover
            import importlib

            entry = importlib.machinery.ModuleSpec(
                name=self.__package__,
                loader=self.__loader__,
            )
        elif name == "__package__":  # pragma no cover
            entry = self.__name__
        else:
            raise AttributeError(f"module {self.__name__!r} has no attribute {name!r}")
        setattr(self, name, entry)
        return entry

    def getByType(self, typename):
        """
        Return a configurable from the fully qualified type name (relative to
        the current namespace).any
        """
        head, tail = split_namespace(typename)
        if head:
            return getattr(self, head).getByType(tail)
        else:
            return getattr(self, tail)
