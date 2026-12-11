# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0

from Configurables import CounterAlg
from Configurables import Gaudi__Monitoring__MessageSvcSink as MessageSvcSink
from Gaudi.Configuration import *

app = ApplicationMgr()
counterAlg = CounterAlg()
app.TopAlg = [counterAlg]
app.EvtMax = 500
app.EvtSel = "NONE"
app.HistogramPersistency = "NONE"
app.ExtSvc += [MessageSvcSink()]
