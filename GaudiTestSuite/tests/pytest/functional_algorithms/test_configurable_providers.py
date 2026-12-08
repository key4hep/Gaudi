#####################################################################################
# (c) Copyright 2026 CERN for the benefit of the LHCb and ATLAS collaborations         #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                            #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################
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
