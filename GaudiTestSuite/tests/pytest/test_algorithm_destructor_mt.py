# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestAlgorithmDestructorMT(GaudiExeTest):
    command = ["gaudirun.py", "-v"]

    def options(self):
        from Configurables import (
            AlgResourcePool,
            ApplicationMgr,
            HiveSlimEventLoopMgr,
            HiveWhiteBoard,
        )
        from Configurables import GaudiTesting__DestructorCheckAlg as dca

        from Gaudi.Configuration import INFO

        algResourcePool = AlgResourcePool(OutputLevel=INFO)
        slimeventloopmgr = HiveSlimEventLoopMgr(
            SchedulerName="AvalancheSchedulerSvc", OutputLevel=INFO
        )
        whiteboard = HiveWhiteBoard("EventDataSvc")

        ApplicationMgr(
            TopAlg=[dca("TopAlg")],
            EvtSel="NONE",
            EvtMax=2,
            EventLoop=slimeventloopmgr,
            ExtSvc=[algResourcePool, whiteboard],
        )

    test_check_line = GaudiExeTest.find_reference_block(
        "Destructor of TopAlg",
    )
