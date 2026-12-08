#####################################################################################
# (c) Copyright 2022-2026 CERN for the benefit of the LHCb and ATLAS collaborations #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                            #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################
"""Conversion of the configuration returned by a ``gaudiexec`` function."""

import ast
import json
import os
import re
from collections.abc import Iterable, Mapping

from ._console import GaudiExecError, echo, log_error

__all__ = ("EXPORT_FORMATS", "collect_configurables", "config2opts", "do_export")


def encode_string(value: str) -> str:
    """Encode a string for Gaudi's property parser.

    The parser only understands escaped backslashes and quotes, other
    characters (e.g. newlines) are passed through unchanged.
    """
    return '"{}"'.format(value.replace("\\", "\\\\").replace('"', '\\"'))


_QUOTED = re.compile(r'"((?:[^"\\]|\\.)*)"|\'((?:[^\'\\]|\\.)*)\'', re.DOTALL)


def _decode(value: str):
    """Decode an option value as Gaudi's property parser does, for comparisons.

    Quoted strings (in either quote style, as GaudiConfig2 uses Python's
    repr) only have escaped backslashes and quotes replaced. Other values are
    decoded as Python literals, or returned unchanged if that fails.
    """
    if m := _QUOTED.fullmatch(value):
        inner = m.group(1) if m.group(1) is not None else m.group(2)
        return re.sub(r"\\([\"'\\])", r"\1", inner)
    try:
        return ast.literal_eval(value)
    except (ValueError, SyntaxError, MemoryError, RecursionError):
        return value


def _export_opts(opts: dict[str, str]) -> bytes:
    # Unlike the property parser used when running the job, the .opts reader
    # does not unescape backslashes, so only double quotes are escaped
    def normalise(value):
        decoded = _decode(value)
        if isinstance(decoded, str):
            return '"{}"'.format(decoded.replace('"', '\\"'))
        return value

    return b"".join(f"{k} = {normalise(v)};\n".encode() for k, v in opts.items())


def _export_yaml(opts: dict[str, str]) -> bytes:
    import yaml

    return yaml.safe_dump(opts).encode()


EXPORT_FORMATS = {
    ".opts": _export_opts,
    ".json": lambda opts: json.dumps(opts, indent=4).encode(),
    ".yaml": _export_yaml,
    ".yml": _export_yaml,
}


def do_export(format: str, opts: dict[str, str]) -> bytes:
    if format not in EXPORT_FORMATS:
        raise GaudiExecError(
            f"Unrecognised export format {format!r}, "
            f"known formats are {', '.join(sorted(EXPORT_FORMATS))}"
        )
    return EXPORT_FORMATS[format](opts)


def collect_configurables(config) -> list:
    """Return the configurables in the object returned by the user function.

    The function may return a mapping whose values are configurables (for
    example a dictionary keyed by component name) or any other iterable of
    configurables. Both GaudiConfig2 and old style configurables are accepted.
    """
    if isinstance(config, Mapping):
        configurables = list(config.values())
    elif isinstance(config, Iterable) and not isinstance(config, str | bytes):
        configurables = list(config)
    else:
        raise GaudiExecError(
            f"The function returned {type(config).__name__}, "
            "expected a mapping or iterable of configurables"
        )

    from GaudiKernel.Proxy.Configurable import Configurable

    invalid = [
        c
        for c in configurables
        if not (hasattr(c, "__opt_properties__") or isinstance(c, Configurable))
    ]
    if invalid:
        raise GaudiExecError(
            f"The function returned objects which are not configurables: {invalid!r}"
        )
    return configurables


def config2opts(config, with_defaults: bool = False) -> dict[str, str]:
    """Convert the result of a ``gaudiexec`` function to a Gaudi options dict.

    Old style configurables are always included, even if they were not
    returned by the function, so that ``ConfigurableUser`` based
    configuration keeps working. The properties of ``ConfigurableUser``
    instances themselves are not included as they are not components.
    """
    configurables = collect_configurables(config)

    from GaudiKernel.Proxy.Configurable import applyConfigurableUsers

    applyConfigurableUsers()

    # Conflicts are only meaningful for explicitly set values so the defaults
    # are merged in afterwards (as in Gaudi.Main.getAllOpts)
    dict_opts_old = _old_style_opts(with_defaults=False)
    dict_opts = _new_style_opts(configurables, with_defaults=False)

    conflicts = sorted(
        n
        for n in set(dict_opts).intersection(dict_opts_old)
        if dict_opts[n] != dict_opts_old[n]
        and _decode(dict_opts[n]) != _decode(dict_opts_old[n])
    )
    if conflicts:
        log_error("Some properties are set in old and new style configuration")
        echo("name: old -> new")
        for n in conflicts:
            echo(f"  {n}: {dict_opts_old[n]} -> {dict_opts[n]}")
        raise GaudiExecError("Conflicting old and new style configuration")

    opts = {**dict_opts_old, **dict_opts}
    # As for gaudirun.py, the environment is only used if the configuration
    # doesn't set the application name and version
    if app_name := os.environ.get("GAUDIAPPNAME"):
        opts.setdefault("ApplicationMgr.AppName", encode_string(app_name))
    if app_version := os.environ.get("GAUDIAPPVERSION"):
        opts.setdefault("ApplicationMgr.AppVersion", encode_string(app_version))

    if with_defaults:
        opts = {
            **_old_style_opts(with_defaults=True),
            **_new_style_opts(configurables, with_defaults=True),
            **opts,
        }
    return opts


def _new_style_opts(configurables, with_defaults: bool) -> dict[str, str]:
    opts = {}
    for c in configurables:
        if hasattr(c, "__opt_properties__"):
            opts.update(c.__opt_properties__(with_defaults))
    return opts


def _old_style_opts(with_defaults: bool) -> dict[str, str]:
    """Return the options set with all old style configurables.

    Unlike ``Gaudi.Main._getAllOpts_old`` all instantiated configurables are
    included, not only those reachable from the ``ApplicationMgr``, as
    components may be created by name at run time. Configurables created
    while reading the properties (e.g. default private tools) are not
    included, as they only contain default values.
    """
    import GaudiKernel.Proxy.Configurable as configurable_module

    Configurable = configurable_module.Configurable
    # AthenaCommon may not provide ConfigurableUser
    ConfigurableUser = getattr(configurable_module, "ConfigurableUser", ())

    opts = {}
    for name, c in list(Configurable.allConfigurables.items()):
        if isinstance(c, ConfigurableUser):
            continue
        items = list(getattr(c, "getValuedProperties", dict)().items())
        if with_defaults:
            items = list(c.getDefaultProperties().items()) + items
        for p, v in items:
            if hasattr(Configurable, "PropertyReference") and isinstance(
                v, Configurable.PropertyReference
            ):
                v = v.__resolve__()
            if hasattr(v, "__opt_value__"):
                v = v.__opt_value__()
            elif isinstance(v, str):
                v = encode_string(v)
            else:
                v = str(v)
            opts[f"{name}.{p}"] = v
    return opts
