# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestBug41136(GaudiExeTest):
    command = ["gaudirun.py", "-v"]
    returncode = 1
    reference = {"messages_count": {"ERROR": 8, "FATAL": 0}}

    def options(self):
        from Configurables import ApplicationMgr, TestToolAlgFailure, TestToolFailing

        tta1 = TestToolAlgFailure(
            "TestAlg1", Tools=[TestToolFailing("Tool")], IgnoreFailure=True
        )
        tta2 = TestToolAlgFailure(
            "TestAlg2", Tools=[TestToolFailing("Tool")], IgnoreFailure=False
        )

        ApplicationMgr(TopAlg=[tta1, tta2], EvtSel="NONE", EvtMax=1)
