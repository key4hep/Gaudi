# SPDX-FileCopyrightText: 2026 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestConfigurableProviders(GaudiExeTest):
    command = ["gaudirun.py"]
    options = """
        ApplicationMgr.TopAlg = {
            "Gaudi::TestSuite::Providers::ConfigurableProviders/Providers",
            "Gaudi::TestSuite::Providers::FinalOwner/FinalOwner"
        };
        ApplicationMgr.EvtSel = "NONE";
        ApplicationMgr.EvtMax = 20;
        ApplicationMgr.HistogramPersistency = "NONE";
    """


class TestMismatchedOwner(GaudiExeTest):
    command = ["gaudirun.py"]
    returncode = 1
    options = """
        ApplicationMgr.TopAlg = {"Gaudi::TestSuite::Providers::MismatchedOwner/Mismatched"};
        ApplicationMgr.EvtSel = "NONE";
        ApplicationMgr.EvtMax = 1;
        ApplicationMgr.HistogramPersistency = "NONE";
    """

    def test_stdout(self, stdout):
        assert b"DerivedClass_t does not match the algorithm's dynamic type" in stdout
        assert b"MismatchedOwner must not execute" not in stdout
