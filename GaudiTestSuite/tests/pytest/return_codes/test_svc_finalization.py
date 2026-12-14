# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestSvcFinalization(GaudiExeTest):
    command = ["gaudirun.py"]
    returncode = 11

    def options(self):
        from Configurables import ApplicationMgr, GaudiTesting__FailingSvc

        app = ApplicationMgr(  # noqa: F841
            TopAlg=[],
            ExtSvc=[GaudiTesting__FailingSvc(Transition="finalize", Mode="failure")],
            EvtSel="NONE",
            EvtMax=5,
        )
