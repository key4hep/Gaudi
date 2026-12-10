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
import pickle

import pytest
from GaudiConfig2 import Configurable, Property
from GaudiConfig2.Configurables import TestConf
from GaudiConfig2.semantics import (
    ComponentHandleSemantics,
    GaudiHandleArraySemantics,
    getSemanticsFor,
)

from GaudiKernel.GaudiHandles import PrivateToolHandle, PrivateToolHandleArray


def test_semantics_lookup():
    assert isinstance(getSemanticsFor("PrivateToolHandle"), ComponentHandleSemantics)
    assert isinstance(getSemanticsFor("PublicToolHandle"), ComponentHandleSemantics)
    assert isinstance(getSemanticsFor("ServiceHandle"), ComponentHandleSemantics)


def test_wrong_type():
    s = getSemanticsFor("PrivateToolHandle")
    with pytest.raises(TypeError):
        s.store(3)

    with pytest.raises(TypeError):
        s.store(TestConf.MyAlg())


def test_from_configurable():
    s = getSemanticsFor("PrivateToolHandle")
    t = s.store(TestConf.SimpleOptsAlgTool())
    assert isinstance(t, TestConf.SimpleOptsAlgTool)


def test_from_typename():
    s = getSemanticsFor("PrivateToolHandle")
    t = s.store("TestConf::SimpleOptsAlgTool/MyTool")
    assert isinstance(t, TestConf.SimpleOptsAlgTool)
    assert t.getName() == "MyTool"


def test_from_type():
    s = getSemanticsFor("PrivateToolHandle")
    t = s.store("TestConf::SimpleOptsAlgTool")
    assert isinstance(t, TestConf.SimpleOptsAlgTool)
    assert t.getName() == "TestConf::SimpleOptsAlgTool"


def test_empty():
    s = getSemanticsFor("PrivateToolHandle")
    t = s.store(None)
    assert isinstance(t, PrivateToolHandle)
    assert t.typeAndName == ""

    t = s.store("")
    assert isinstance(t, PrivateToolHandle)
    assert t.typeAndName == ""


def test_in_alg():
    alg1 = TestConf.AlgWithComplexProperty()
    alg2 = TestConf.AlgWithComplexProperty()

    alg1.TH.AString = "Alg1"
    alg2.TH.AString = "Alg2"

    assert alg1.TH.getName() == "SomeTool"
    assert isinstance(alg1.TH, TestConf.MyTool)
    assert isinstance(alg2.TH, TestConf.MyTool)
    assert alg1.TH is not alg2.TH
    assert alg1.TH.AString == "Alg1"
    assert alg2.TH.AString == "Alg2"


def test_alg_empty_handle():
    alg = TestConf.AlgWithComplexProperty()
    with pytest.raises(AttributeError):
        alg.EmptyTH.AString = "foo"


def test_assign_owned_private_tool():
    alg = TestConf.AlgWithComplexProperty("Owner")
    tool = TestConf.MyTool("Owner.Local", AString="configured")

    alg.TH = tool
    assert alg.TH is tool
    assert alg.is_property_set("TH")
    assert alg.__opt_properties__()["Owner.TH"] == "'TestConf::MyTool/Local'"
    assert tool.__opt_properties__()["Owner.Local.AString"] == "'configured'"


@pytest.mark.parametrize("assignment", [str, PrivateToolHandle])
@pytest.mark.parametrize(
    ("name", "exported_name"),
    [("Owner.Local", "Local"), ("Local", "Local"), ("Other.Local", "Other.Local")],
)
def test_explicit_private_tool_option(assignment, name, exported_name):
    alg = TestConf.AlgWithComplexProperty("Owner")
    alg.TH = assignment(f"TestConf::MyTool/{name}")
    assert alg.TH.name == name
    assert alg.__opt_properties__()["Owner.TH"] == repr(
        f"TestConf::MyTool/{exported_name}"
    )


def test_public_tool_name_remains_qualified():
    class Owner(Configurable):
        __cpp_type__ = "Owner"
        Tool = Property("PublicToolHandle", None)

    owner = Owner("Owner", Tool=TestConf.MyTool("Owner.Local"))
    assert owner.__opt_properties__()["Owner.Tool"] == "'TestConf::MyTool/Owner.Local'"


@pytest.mark.parametrize("name", ["TH", "THA"])
def test_inherited_private_tool_export_is_normalized(monkeypatch, name):
    alg = TestConf.AlgWithComplexProperty("Owner")
    descriptor = type(alg)._descriptors[name]

    class InheritedSemantics(type(descriptor.semantics)):
        pass

    semantics = InheritedSemantics(descriptor.cpp_type)
    semantics.name = name
    monkeypatch.setattr(descriptor, "semantics", semantics)
    tool = TestConf.MyTool("Owner.Local")
    is_array = name == "THA"
    setattr(alg, name, [tool] if is_array else tool)
    expected = "'TestConf::MyTool/Local'"
    assert alg.__opt_properties__()[f"Owner.{name}"] == (
        f"[{expected}]" if is_array else expected
    )


def test_custom_array_option_representation_is_unchanged(monkeypatch):
    class CustomSemantics(GaudiHandleArraySemantics):
        def opt_value(self, value):
            return value[0].toStringProperty()

    alg = TestConf.AlgWithComplexProperty("Owner")
    semantics = CustomSemantics("PrivateToolHandleArray")
    semantics.name = "THA"
    monkeypatch.setattr(type(alg)._descriptors["THA"], "semantics", semantics)
    alg.THA = [TestConf.MyTool("Owner.Local")]
    assert alg.__opt_properties__()["Owner.THA"] == "'TestConf::MyTool/Owner.Local'"


def test_assign_private_tool_before_naming(with_global_instances):
    alg = TestConf.AlgWithComplexProperty()
    tool = TestConf.MyTool("Owner.Local")
    alg.TH = tool
    alg.name = "Owner"
    assert alg.TH is tool
    assert alg.__opt_properties__()["Owner.TH"] == "'TestConf::MyTool/Local'"


def test_owned_private_tool_survives_serialization():
    alg = TestConf.AlgWithComplexProperty("Owner")
    tool = TestConf.MyTool("Owner.Local", AString="configured")
    alg.TH = alg.EmptyTH = tool

    restored, restored_tool = pickle.loads(pickle.dumps((alg, tool)))
    assert restored.TH is restored.EmptyTH is restored_tool
    assert restored.__opt_properties__()["Owner.TH"] == "'TestConf::MyTool/Local'"

    namespace = {
        "AlgWithComplexProperty": TestConf.AlgWithComplexProperty,
        "MyTool": TestConf.MyTool,
    }
    restored = eval(repr(alg), namespace)
    assert restored.TH.AString == "configured"
    assert restored.__opt_properties__() == alg.__opt_properties__()


def test_clone_passes_private_tool_to_constructor(with_global_instances):
    class OwnerWithTool(Configurable):
        __cpp_type__ = "OwnerWithTool"
        TH = Property("PrivateToolHandle", None)

        def __init__(self, name, TH):
            super().__init__(name, TH=TH)

    tool = TestConf.MyTool("Owner.Local", AString="configured")
    alg = OwnerWithTool("Owner", tool)
    occupied = TestConf.MyTool("Clone.Local")
    clone = alg.clone("Clone")
    assert clone.TH is tool
    assert Configurable.instances["Clone.Local"] is occupied
    assert clone.__opt_properties__()["Clone.TH"] == "'TestConf::MyTool/Owner.Local'"


@pytest.mark.parametrize("object_first", [False, True])
def test_merge_private_tool_with_explicit_reference(object_first):
    first = TestConf.AlgWithComplexProperty("Owner")
    second = TestConf.AlgWithComplexProperty("Owner")
    direct, explicit = (first, second) if object_first else (second, first)
    direct.TH = TestConf.MyTool("Owner.Local", AString="configured")
    explicit.TH = "TestConf::MyTool/Owner.Local"

    first.merge(second)
    assert first.TH.AString == "configured"
    assert first.__opt_properties__()["Owner.TH"] == "'TestConf::MyTool/Local'"


#################################################################################
# Tests for GaudiHandleArraySemantics
#################################################################################


def test_array_from_list():
    s = getSemanticsFor("PrivateToolHandleArray")
    h = s.store([])
    assert isinstance(h, PrivateToolHandleArray)


def test_array_option_value_is_a_sequence():
    s = getSemanticsFor("PrivateToolHandleArray")
    h = s.store(["TestConf::MyTool/First", "TestConf::MyTool/Second"])

    assert s.opt_value(h) == [
        "TestConf::MyTool/First",
        "TestConf::MyTool/Second",
    ]


def test_array_option_representation_is_not_quoted():
    alg = TestConf.AlgWithComplexProperty(
        "Alg",
        THA=["TestConf::MyTool/First", "TestConf::MyTool/Second"],
    )

    assert alg.__opt_properties__()["Alg.THA"] == (
        "['TestConf::MyTool/First','TestConf::MyTool/Second']"
    )


def test_owned_private_tool_array_entries_use_local_names():
    alg = TestConf.AlgWithComplexProperty("Owner")
    assigned = TestConf.MyTool("Assigned", parent=alg, AString="configured")
    appended = TestConf.MyTool("Owner.Appended")
    explicit = PrivateToolHandle("TestConf::MyTool/Owner.Handle")
    other = TestConf.MyTool("Other.Local")
    alg.THA = [
        assigned,
        "TestConf::MyTool/Owner.Literal",
        explicit,
        other,
        "TestConf::MyTool/Owner.Public:PUBLIC",
    ]
    alg.THA.append(appended)

    assert alg.__opt_properties__()["Owner.THA"] == (
        "['TestConf::MyTool/Assigned','TestConf::MyTool/Literal',"
        "'TestConf::MyTool/Handle','TestConf::MyTool/Other.Local',"
        "'TestConf::MyTool/Owner.Public:PUBLIC','TestConf::MyTool/Appended']"
    )
    assert alg.THA[0] is assigned
    assert alg.THA[2] is explicit
    assert alg.THA[5] is appended
    assert assigned.__opt_properties__()["Owner.Assigned.AString"] == "'configured'"


def test_array_merge():
    s = getSemanticsFor("PrivateToolHandleArray")

    # Two different tools
    h1 = s.store([TestConf.MyTool("a")])
    h2 = s.store([TestConf.MyTool("b")])
    s.merge(h1, h2)
    assert len(h2) == 2

    # Same tool
    tool = TestConf.MyTool("a")
    h1 = s.store([tool])
    h2 = s.store([tool])
    s.merge(h1, h2)
    assert h2 == [tool]

    # Conflicting properties
    h1 = s.store([TestConf.MyTool(AString="a")])
    h2 = s.store([TestConf.MyTool(AString="b")])

    with pytest.raises(ValueError):
        s.merge(h1, h2)
