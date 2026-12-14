# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestAlgFailure(GaudiExeTest):
    command = ["gaudirun.py"]
    returncode = 3

    def options(self):
        from Configurables import ApplicationMgr
        from Configurables import GaudiTesting__StopLoopAlg as sla

        app = ApplicationMgr(  # noqa: F841
            TopAlg=[sla(EventCount=3, Mode="failure")], EvtSel="NONE", EvtMax=5
        )
