# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from Configurables import ApplicationMgr, EventDataSvc, Gaudi__Sequencer
from Configurables import GaudiTesting__EvenEventsFilter as EvenEvents
from Configurables import GaudiTesting__OddEventsFilter as OddEvents
from Configurables import RecordOutputStream, ReplayOutputStream
from Configurables import SubAlg as EmptyAlg

outDelegate = ReplayOutputStream()
outDelegate.OutputStreams = [EmptyAlg("Stream1"), EmptyAlg("Stream2")]

oddEvtSelect = Gaudi__Sequencer("OddEventsSelection")
oddEvtSelect.Members = [
    OddEvents("OddEvents"),
    RecordOutputStream("Rec1", OutputStreamName="Stream1"),
]

evenEvtSelect = Gaudi__Sequencer("EvenEventsSelection")
evenEvtSelect.Members = [
    EvenEvents("EvenEvents"),
    RecordOutputStream("Rec2", OutputStreamName="Stream2"),
]

app = ApplicationMgr(EvtSel="NONE", EvtMax=4)
app.TopAlg = [EmptyAlg("EventInit"), evenEvtSelect, oddEvtSelect]
app.OutStream = [outDelegate]

EventDataSvc(ForceLeaves=True)

# from Gaudi.Configuration import VERBOSE
# from Configurables import MessageSvc
# MessageSvc(OutputLevel=VERBOSE)
