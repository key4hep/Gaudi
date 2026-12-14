# SPDX-FileCopyrightText: 2022 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0


def test_property_default(with_global_instances):
    import GaudiConfig2.Configurables.TestConf as TC

    a = TC.AlgWithComplexProperty()
    b = TC.AlgWithComplexProperty()
    # check we actually have two instances
    assert id(a) != id(b)
    # the two instances have the same value so far
    assert a.DefProp.AString == b.DefProp.AString
    # and its not dummy
    assert a.DefProp.AString != "dummy"
    # now we change one and that should not affect the other
    orig_b_value = b.DefProp.AString
    a.DefProp.AString = "dummy"
    assert a.DefProp.AString == "dummy"
    assert b.DefProp.AString == orig_b_value


def test_sequence_property_default(with_global_instances):
    import GaudiConfig2.Configurables.TestConf as TC

    a = TC.AlgWithComplexProperty()
    b = TC.AlgWithComplexProperty()
    # check we actually have two instances
    assert id(a) != id(b)
    # the two instances have the same value so far
    assert a.VS == b.VS
    # now we change one and that should not affect the other
    a.VS.append("dummy")
    assert list(a.VS) == ["dummy"]
    assert list(b.VS) == []


def test_set_property_default(with_global_instances):
    import GaudiConfig2.Configurables.TestConf as TC

    a = TC.AlgWithComplexProperty()
    b = TC.AlgWithComplexProperty()
    # check we actually have two instances
    assert id(a) != id(b)
    # the two instances have the same value so far
    assert a.VS == b.VS
    # now we change one and that should not affect the other
    a.VS.append("dummy")
    assert list(a.VS) == ["dummy"]
    assert list(b.VS) == []
