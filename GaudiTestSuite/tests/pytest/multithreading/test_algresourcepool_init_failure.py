# SPDX-FileCopyrightText: 2026 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class Test(GaudiExeTest):
    """
    A top algorithm whose initialize() returns FAILURE (without throwing) makes
    the job fail cleanly when it is created by the AlgResourcePool.
    """

    command = ["gaudirun.py"]
    returncode = 1

    def options(self):
        from Configurables import (
            AlgResourcePool,
            ApplicationMgr,
            HiveSlimEventLoopMgr,
            HiveWhiteBoard,
        )
        from Configurables import GaudiTesting__CustomIncidentAlg as CustomIncidentAlg

        slimeventloopmgr = HiveSlimEventLoopMgr(SchedulerName="AvalancheSchedulerSvc")
        ApplicationMgr(
            # without the Incident property, initialize() returns FAILURE
            TopAlg=[CustomIncidentAlg("InitFailAlg")],
            EvtSel="NONE",
            EvtMax=1,
            EventLoop=slimeventloopmgr,
            ExtSvc=[AlgResourcePool(), HiveWhiteBoard("EventDataSvc")],
        )

    test_check_line = GaudiExeTest.find_reference_block(
        """
        AlgorithmManager     ERROR Failed to initialize algorithm: [InitFailAlg]
        AlgResourcePool      ERROR Unable to create or initialize Algorithm: GaudiTesting::CustomIncidentAlg/InitFailAlg
        """
    )
