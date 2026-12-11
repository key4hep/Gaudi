# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
###############################################################
# Job options file
# ==============================================================
from Configurables import ApplicationMgr, AvalancheSchedulerSvc
from Configurables import Gaudi__TestSuite__IntDataConsumer as IntDataConsumer
from Configurables import GaudiTestSuiteCommonConf, HiveSlimEventLoopMgr, HiveWhiteBoard
from Gaudi.Configuration import ERROR, WARNING

threads = 1

GaudiTestSuiteCommonConf()

slimeventloopmgr = HiveSlimEventLoopMgr(
    SchedulerName="AvalancheSchedulerSvc", OutputLevel=ERROR
)
whiteboard = HiveWhiteBoard("EventDataSvc")

scheduler = AvalancheSchedulerSvc(ThreadPoolSize=threads, OutputLevel=WARNING)

ApplicationMgr(
    TopAlg=[IntDataConsumer()],
    EvtMax=10,
    EvtSel="NONE",
    EventLoop=slimeventloopmgr,
    ExtSvc=[whiteboard],
)
