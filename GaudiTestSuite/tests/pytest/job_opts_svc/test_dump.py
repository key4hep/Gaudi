# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestJobOptionsDump(GaudiExeTest):
    command = ["gaudirun.py"]
    environment = ["JOBOPTSDUMPFILE=start.dump", "JOBOPTSDUMPFILESTOP=stop.dump"]

    def options(self):
        from Configurables import HelloWorld

        from Gaudi.Configuration import ApplicationMgr

        app = ApplicationMgr(EvtSel="NONE", EvtMax=1)

        app.TopAlg = [HelloWorld()]

    test_start_line = GaudiExeTest.find_reference_block(
        """
        JobOptionsSvc         INFO Properties are dumped into "start.dump"
        ApplicationMgr        INFO Application Manager Started successfully
        """
    )
    test_stop_line = GaudiExeTest.find_reference_block(
        """
        JobOptionsSvc         INFO Properties are dumped into "stop.dump"
        ApplicationMgr        INFO Application Manager Stopped successfully
        """
    )

    def test_dumps_exist(self):
        assert (self.cwd / "start.dump").is_file()
        assert (self.cwd / "stop.dump").is_file()
