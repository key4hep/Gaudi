# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
###############################################################
# Job options file
# ==============================================================
from Configurables import (
    AlgResourcePool,
    AvalancheSchedulerSvc,
    HiveSlimEventLoopMgr,
    HiveWhiteBoard,
    ReEntAlg,
)
from Gaudi.Configuration import *

# from Configurables import GaudiTestSuiteCommonConf
# GaudiTestSuiteCommonConf()

nSlots = 3
nThread = 3

algCard = 0

# msgFmt = "% F%40W%S%4W%s%e%7W%R%T %0W%M"
# msgSvc = MessageSvc()
# msgSvc.Format = msgFmt

scheduler = AvalancheSchedulerSvc(ThreadPoolSize=nThread)
algResourcePool = AlgResourcePool()
slimeventloopmgr = HiveSlimEventLoopMgr(SchedulerName=scheduler)
whiteboard = HiveWhiteBoard("EventDataSvc", EventSlots=nSlots)

myralg = ReEntAlg("ReEntAlg", OutputLevel=INFO, Cardinality=algCard, SleepFor=2000)

ApplicationMgr(
    EvtMax=10,
    EvtSel="NONE",
    HistogramPersistency="NONE",
    EventLoop=slimeventloopmgr,
    ExtSvc=[algResourcePool, whiteboard],
    TopAlg=[myralg],
    OutputLevel=INFO,
    MessageSvcType="InertMessageSvc",
)
