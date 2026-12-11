# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
###############################################################
# Job options file
# ==============================================================
from Configurables import (
    AlgResourcePool,
    GaudiTestSuiteCommonConf,
    HiveSlimEventLoopMgr,
    HiveWhiteBoard,
    MyAlgorithm,
    ToolSvc,
)
from Gaudi.Configuration import *

GaudiTestSuiteCommonConf()

myalg = MyAlgorithm(
    "MyAlg",
    PrivateToolsOnly=True,
    Cardinality=20,
    # this is needed because by default (for testing)
    # MyAlgorithm default configuration is meant to fail
    InvalidToolHandle="",
)

ToolSvc(OutputLevel=INFO)

algResourcePool = AlgResourcePool(OutputLevel=INFO)
slimeventloopmgr = HiveSlimEventLoopMgr(
    SchedulerName="AvalancheSchedulerSvc", OutputLevel=INFO
)
whiteboard = HiveWhiteBoard("EventDataSvc")

ApplicationMgr(
    EvtMax=1,
    EvtSel="NONE",
    HistogramPersistency="NONE",
    EventLoop=slimeventloopmgr,
    ExtSvc=[algResourcePool, whiteboard],
    TopAlg=[myalg],
)
