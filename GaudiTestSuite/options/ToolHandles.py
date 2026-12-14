# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from Configurables import AvalancheSchedulerSvc
from Configurables import Gaudi__TestSuite__THDataConsumer as THDataConsumer
from Configurables import Gaudi__TestSuite__THDataProducer as THDataProducer
from Configurables import Gaudi__TestSuite__THDataProducer2 as THDataProducer2
from Configurables import HiveSlimEventLoopMgr, HiveWhiteBoard
from Gaudi.Configuration import *

# Application setup
whiteboard = HiveWhiteBoard("EventDataSvc", EventSlots=2)
slimeventloopmgr = HiveSlimEventLoopMgr(OutputLevel=INFO)
scheduler = AvalancheSchedulerSvc(ThreadPoolSize=2)

# - Algorithms
topalgs = [
    THDataProducer("THDataProducer", OutputLevel=DEBUG),
    THDataProducer2("THDataProducer2", OutputLevel=DEBUG),
    THDataConsumer("THDataConsumer", OutputLevel=DEBUG),
]

topalgs[-1].FloatTool.OutputLevel = INFO

# Application manager
app = ApplicationMgr(
    EvtMax=4,
    ExtSvc=[whiteboard],
    EventLoop=slimeventloopmgr,
    TopAlg=topalgs,
    EvtSel="NONE",
)
