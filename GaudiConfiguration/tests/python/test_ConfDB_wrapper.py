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
import pytest


@pytest.fixture
def database_view():
    import sys

    from GaudiConfig2 import ConfigurablesDB

    roots = []

    def create(*, factory=None):
        root = f"_test_component_view_{len(roots)}"
        roots.append(root)
        return ConfigurablesDB(root, factory=factory)

    yield create
    for name in tuple(sys.modules):
        if any(name == root or name.startswith(root + ".") for root in roots):
            del sys.modules[name]


def test_custom_factory_is_lazy_and_shared_by_namespaces(database_view):
    calls = []

    def factory(name, **record):
        calls.append((name, record))
        return object()

    view = database_view(factory=factory)
    assert not calls
    result = view.getByType("Gaudi::TestSuite::Test1")
    assert result is view.Gaudi.TestSuite.Test1
    assert len(calls) == 1
    assert calls[0] == (
        "Test1",
        {
            "__module__": view.__name__ + ".Gaudi.TestSuite",
            "__qualname__": "Test1",
            "__cpp_type__": "Gaudi::TestSuite::Test1",
        },
    )
    with pytest.raises(AttributeError):
        view.getByType("Gaudi::Missing")
    assert len(calls) == 1


def test_default_factory_is_bound_at_construction(database_view, monkeypatch):
    from GaudiConfig2 import _configurables

    original = _configurables.makeConfigurableClass
    calls = []

    def factory(name, **record):
        calls.append(name)
        return original(name, **record)

    monkeypatch.setattr(_configurables, "makeConfigurableClass", factory)
    view = database_view()
    assert not calls

    def reject(*args, **kwargs):
        pytest.fail("default factory was imported again during lookup")

    monkeypatch.setattr(_configurables, "makeConfigurableClass", reject)
    assert view.TestConf.MyAlg.__cpp_type__ == "TestConf::MyAlg"
    assert calls == ["MyAlg"]


def test_default_factory_uses_records_without_copying(database_view, monkeypatch):
    from GaudiConfig2 import _db

    def reject(*args, **kwargs):
        pytest.fail("default factory deep-copied a database record")

    monkeypatch.setattr(_db.copy, "deepcopy", reject)
    assert database_view().TestConf.AlgWithVectors.getDefaultProperty("VS") == []


def test_custom_factory_preserves_template_aliases(database_view):
    calls = []

    def factory(name, **record):
        calls.append(record["__cpp_type__"])
        return object()

    view = database_view(factory=factory)
    name = "TemplatedAlg<int, std::vector<std::string, std::allocator<std::string> > >"
    alias = "TemplatedAlg_int_std__vector_std__string_std__allocator_std__string_s_s_"
    result = view.getByType("TestConf::" + name)
    assert result is getattr(view.TestConf, alias)
    assert result is view.getByType("TestConf::" + name.replace(" ", ""))
    assert calls == ["TestConf::" + name]


def test_custom_factory_can_build_frozen_metadata(database_view, monkeypatch):
    from dataclasses import dataclass

    from GaudiConfig2 import Configurable, Property, _configurables, semantics
    from GaudiConfig2._db import _DB

    monkeypatch.setitem(
        _DB,
        "Example::Metadata",
        {
            "__component_type__": "AlgTool",
            "__interfaces__": ("IExample",),
            "__doc__": "Example component",
            "properties": {"Flag": ("int", False, "Example property", "bool")},
        },
    )

    @dataclass(frozen=True)
    class Metadata:
        cpp_type: str
        kind: str
        interfaces: tuple
        documentation: str
        properties: tuple

    def factory(name, **record):
        properties = []
        for property_name, args in record["properties"].items():
            descriptor = Property(*args)
            # Explicit semantics must take precedence over the declared type.
            assert isinstance(descriptor.semantics, semantics.BoolSemantics)
            properties.append((property_name, descriptor.default, descriptor.__doc__))
        return Metadata(
            record["__cpp_type__"],
            record["__component_type__"],
            record["__interfaces__"],
            record["__doc__"],
            tuple(properties),
        )

    def reject_class_creation(*args, **kwargs):
        raise AssertionError("metadata discovery constructed a Configurable class")

    monkeypatch.setattr(_configurables, "makeConfigurableClass", reject_class_creation)
    before = dict(Configurable.instances)
    value = database_view(factory=factory).getByType("Example::Metadata")
    assert value == Metadata(
        "Example::Metadata",
        "AlgTool",
        ("IExample",),
        "Example component",
        (("Flag", False, "Example property"),),
    )
    assert isinstance(hash(value), int)
    assert Configurable.instances == before


def test_factory_records_and_caches_are_independent(database_view):
    from GaudiConfig2 import Configurables

    def factory(name, **record):
        record["properties"]["VS"][1].append("changed")
        return record

    first = database_view(factory=factory).TestConf.AlgWithVectors
    second = database_view(factory=factory).TestConf.AlgWithVectors
    assert first is not second
    assert first["properties"]["VS"][1] == ["changed"]
    assert second["properties"]["VS"][1] == ["changed"]
    assert Configurables.TestConf.AlgWithVectors.getDefaultProperty("VS") == []
    assert database_view().TestConf.AlgWithVectors.getDefaultProperty("VS") == []


def test_invalid_factory(database_view):
    with pytest.raises(TypeError, match="factory must be callable"):
        database_view(factory=42)


def test_factory_failure_is_not_cached(database_view):
    calls = []

    def factory(name, **record):
        calls.append(name)
        raise ValueError("cannot construct metadata")

    view = database_view(factory=factory)
    for _ in range(2):
        with pytest.raises(ValueError, match="cannot construct metadata"):
            view.TestConf.MyAlg
    assert calls == ["MyAlg", "MyAlg"]


def test_import():
    import GaudiConfig2.Configurables
    from GaudiConfig2 import Configurables

    assert Configurables
    assert GaudiConfig2.Configurables is Configurables


def test_entries():
    from GaudiConfig2 import Configurables as C

    assert set(C.__all__) == set(["MyAlgorithm", "MyOtherAlg", "Gaudi", "TestConf"])
    assert set(C.Gaudi.__all__) == set(["SomeAlg", "TestSuite", "Foundation"])
    assert set(C.Gaudi.TestSuite.__all__) == set(["Test1"])
    assert set(C.Gaudi.Foundation.__all__) == set(["Service"])

    try:
        C.Gaudi.NotThere
        assert False, "AttributeError expected"
    except AttributeError:
        pass

    assert "SomeAlg" not in dir(C.Gaudi)  # not loaded yet
    assert hasattr(C.Gaudi, "SomeAlg")  # this loads it
    assert "SomeAlg" in dir(C.Gaudi)  # now it's loaded

    assert C.TestConf.MyAlg.__cpp_type__ == "TestConf::MyAlg"

    name = "TemplatedAlg<int, std::vector<std::string, std::allocator<std::string> > >"
    alt_name = (
        "TemplatedAlg_int_std__vector_std__string_std__allocator_std__string_s_s_"
    )
    assert getattr(C.TestConf, name) is getattr(C.TestConf, alt_name)


def test_get_by_full_type():
    from GaudiConfig2 import Configurables as C

    assert C.getByType("TestConf::MyAlg") is C.TestConf.MyAlg
    name = "TemplatedAlg<int, std::vector<std::string, std::allocator<std::string> > >"
    assert C.getByType("TestConf::" + name) is getattr(C.TestConf, name)


def test_get_by_full_type_ignore_spaces():
    from GaudiConfig2 import Configurables as C

    name = "TemplatedAlg<int, std::vector<std::string, std::allocator<std::string> > >"
    stripped_name = name.replace(" ", "")
    assert C.getByType("TestConf::" + name) is C.getByType("TestConf::" + stripped_name)
    mix_name = name.replace(" ", "", 1)
    assert C.getByType("TestConf::" + name) is C.getByType("TestConf::" + mix_name)


def get_get_by_full_type_missing():
    from GaudiConfig2 import Configurables as C

    with pytest.raises(AttributeError):
        C.getByType("Gaudi::NotThere")


def test_confdb(monkeypatch, tmp_path):
    import os
    import shelve

    import GaudiConfig2._db

    import GaudiPluginService.cpluginsvc

    monkeypatch.setattr(
        GaudiPluginService.cpluginsvc,
        "GAUDI_DEFAULT_PLUGIN_PATH",
        [tmp_path.as_posix(), tmp_path.as_posix() + "_not_there"],
    )

    with shelve.open(tmp_path.joinpath("test1.confdb2")) as db:
        db.update((f"Cls{i}", {"properties": {"IntA": ("int", i)}}) for i in range(5))
    if not os.path.exists(tmp_path.joinpath("test1.confdb2")):
        tmp_path.joinpath("test1.confdb2").touch()

    with shelve.open(tmp_path.joinpath("test2.confdb2")) as db:
        db.update(
            (f"Cls{i}", {"properties": {"IntB": ("int", i)}}) for i in range(3, 8)
        )
    if not os.path.exists(tmp_path.joinpath("test2.confdb2")):
        tmp_path.joinpath("test2.confdb2").touch()

    db = GaudiConfig2._db.ConfDB2()
    assert set(db) == set(f"Cls{i}" for i in range(8))
    assert "Cls1" in db and "Cls9" not in db
    assert "IntA" in db["Cls1"]["properties"]
    assert "IntA" in db["Cls4"]["properties"]
    assert "IntB" in db["Cls7"]["properties"]
