# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestStopRun(GaudiExeTest):
    command = ["gaudirun.py"]
    returncode = 4

    def options(self):
        from Configurables import ApplicationMgr, GaudiTesting__StopLoopAlg

        app = ApplicationMgr(  # noqa: F841
            TopAlg=[GaudiTesting__StopLoopAlg(EventCount=3, Mode="stopRun")],
            EvtSel="NONE",
            EvtMax=5,
        )
