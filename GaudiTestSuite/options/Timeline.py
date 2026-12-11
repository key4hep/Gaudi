# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
#
# Write a DST and a miniDST, including File Summary Records
#

from Configurables import Gaudi__TestSuite__FloatDataConsumer as FloatDataConsumer
from Configurables import Gaudi__TestSuite__IntDataConsumer as IntDataConsumer
from Configurables import Gaudi__TestSuite__IntDataProducer as IntDataProducer
from Configurables import (
    Gaudi__TestSuite__IntIntToFloatFloatData as IntIntToFloatFloatData,
)
from Configurables import Gaudi__TestSuite__IntToFloatData as IntToFloatData
from Configurables import TimelineSvc
from Gaudi.Configuration import *

# Application setup
app = ApplicationMgr()
# - Algorithms
OtherIntDataProducer = IntDataProducer("OtherIntDataProducer")
OtherIntDataProducer.OutputLocation = "/Event/MyOtherInt"
app.TopAlg = [
    IntDataProducer("IntDataProducer"),
    OtherIntDataProducer,
    IntDataConsumer("IntDataConsumer"),
    IntToFloatData("IntToFloatData"),
    IntIntToFloatFloatData("IntIntToFloatFloatData"),
    FloatDataConsumer("FloatDataConsumer"),
]
# - Events
app.EvtMax = 2
app.EvtSel = "NONE"
app.HistogramPersistency = "NONE"
# - Activate timeline service
TimelineSvc(RecordTimeline=True, DumpTimeline=True, TimelineFile="myTimeline.csv")
