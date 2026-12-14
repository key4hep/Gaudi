# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestInputFile(GaudiExeTest):
    command = ["gaudirun.py", "-v"]
    returncode = 2

    def options(self):
        from Configurables import ApplicationMgr, EventSelector, GaudiPersistency
        from Configurables import GaudiTesting__StopLoopAlg as sla

        GaudiPersistency()

        EventSelector(
            Input=["DATAFILE='PFN:none.dst'  SVC='Gaudi::RootEvtSelector' OPT='READ'"]
        )

        app = ApplicationMgr(TopAlg=[sla(EventCount=3, Mode="failure")], EvtMax=5)  # noqa: F841

    def test_check_line(self, stdout):
        expected = b"/none.dst does not exist"
        assert expected in stdout
