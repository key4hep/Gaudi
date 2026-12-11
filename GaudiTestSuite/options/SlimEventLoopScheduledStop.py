# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
###############################################################
# Job options file
# ==============================================================
from Configurables import (
    ApplicationMgr,
    AvalancheSchedulerSvc,
    GaudiTestSuiteCommonConf,
    HiveSlimEventLoopMgr,
    HiveWhiteBoard,
    StopperAlg,
)
from Gaudi.Configuration import ERROR, WARNING

threads = 1

GaudiTestSuiteCommonConf()

myalg = StopperAlg(
    "StopperAlg",
)

slimeventloopmgr = HiveSlimEventLoopMgr(
    SchedulerName="AvalancheSchedulerSvc", OutputLevel=ERROR
)
whiteboard = HiveWhiteBoard("EventDataSvc")

scheduler = AvalancheSchedulerSvc(ThreadPoolSize=threads, OutputLevel=WARNING)

ApplicationMgr(
    TopAlg=[myalg],
    EvtMax=10,
    EvtSel="NONE",
    EventLoop=slimeventloopmgr,
    ExtSvc=[whiteboard],
)
