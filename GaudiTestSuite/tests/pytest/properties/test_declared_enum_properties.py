#####################################################################################
# (c) Copyright 2026 CERN for the benefit of the LHCb and ATLAS collaborations      #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                             #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################
from GaudiTesting import GaudiExeTest

EXPECTED_VALUES = """
    EnumAlg               INFO Mode = Write, Modes = [ 'Write' , 'Read' , 'Write' ], UniqueModes = [ 'Read' , 'Write' ]
    """


class TestDeclaredEnumProperties(GaudiExeTest):
    command = ["gaudirun.py"]

    def options(self):
        from Configurables import (
            ApplicationMgr,
            Gaudi__TestSuite__DeclaredEnumPropertyAlg,
        )

        alg = Gaudi__TestSuite__DeclaredEnumPropertyAlg(
            "EnumAlg",
            Mode="Append",
            Modes=["Write", "Read", "Append"],
            UniqueModes=["Write", "Read", "Append"],
        )
        ApplicationMgr(TopAlg=[alg], EvtSel="NONE", EvtMax=1)

    test_values = GaudiExeTest.find_reference_block(EXPECTED_VALUES)


def config2(**overrides):
    from GaudiConfig2 import Configurables as C

    properties = dict(
        Mode="Append",
        Modes=["Write", "Read", "Append"],
        UniqueModes=["Write", "Read", "Append"],
    )
    properties.update(overrides)
    alg = C.Gaudi.TestSuite.DeclaredEnumPropertyAlg("EnumAlg", **properties)
    return [C.ApplicationMgr(TopAlg=[alg], EvtSel="NONE", EvtMax=1), alg]


class TestDeclaredEnumPropertiesConf2(GaudiExeTest):
    command = ["gaudirun.py", f"{__file__}:config2"]

    test_values = GaudiExeTest.find_reference_block(EXPECTED_VALUES)


def invalid_vector():
    return config2(Modes=["Read", "Unsupported"])


def invalid_set():
    return config2(UniqueModes=["Read", "Unsupported"])


class InvalidEnumContainer(GaudiExeTest):
    returncode = 1

    def test_error_message(self, stdout: bytes):
        assert b"Unsupported" in stdout
        assert b"allowed names: Read, Write, Update, Append" in stdout
        assert f"for property '{self.property_name}'".encode() in stdout


class TestInvalidEnumVector(InvalidEnumContainer):
    command = ["gaudirun.py", f"{__file__}:invalid_vector"]
    property_name = "Modes"


class TestInvalidEnumSet(InvalidEnumContainer):
    command = ["gaudirun.py", f"{__file__}:invalid_set"]
    property_name = "UniqueModes"


def test_genconf_defaults():
    from Configurables import Gaudi__TestSuite__DeclaredEnumPropertyAlg

    defaults = Gaudi__TestSuite__DeclaredEnumPropertyAlg.getDefaultProperties()
    assert defaults["Mode"] == "Read"
    assert defaults["Modes"] == ["Read"]
    assert defaults["UniqueModes"] == ["Update"]


def test_genconf_defaults_conf2():
    from GaudiConfig2 import Configurables as C

    alg = C.Gaudi.TestSuite.DeclaredEnumPropertyAlg()
    assert alg.Mode == "Read"
    assert list(alg.Modes) == ["Read"]
    assert list(alg.UniqueModes) == ["Update"]
