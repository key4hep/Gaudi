# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0

# see implementation of Gaudi_Test_MySuperAlg in GaudiTestSuite/Configuration.py
from Configurables import AlgTimingAuditor, EventLoopMgr
from Configurables import Gaudi__TestSuite__EventCounter as GE_EventCounter
from Configurables import Gaudi_Test_MySuperAlg as MySuperAlg
from Configurables import GaudiTestSuiteCommonConf, HelloWorld, ParentAlg, StopperAlg
from Gaudi.Configuration import *
from GaudiConfig.ControlFlow import seq

###############################################################
# Job options file
###############################################################


GaudiTestSuiteCommonConf()

s1 = MySuperAlg("s1", OutputLevel=INFO)
s2 = MySuperAlg("s2", OutputLevel=WARNING)
top = s1 >> s2

MySuperAlg("s2", PercentPass=75, OutputLevel=DEBUG)

# -----------------------------------------------------------------
# Testing the new GaudiSequencer
# -----------------------------------------------------------------
sand = HelloWorld("AND") & GE_EventCounter("ANDCounter")
sor = HelloWorld("OR") | GE_EventCounter("ORCounter")

try:
    MySuperAlg("AND")
    raise RuntimeError("we should not be able to retype to SuperAlgorithm")
except AssertionError:
    pass  # it's expected

all = ParentAlg() >> StopperAlg(StopCount=20) >> top >> sand >> sor

print("# --- Configured Control Flow Expression:")
print("#", all)
print("# ---")
EventLoopMgr(PrintControlFlowExpression=True)

# -----------------------------------------------------------------
ApplicationMgr(
    TopAlg=[all],
    EvtMax=10,  # events to be processed (default is 10)
    EvtSel="NONE",  # do not use any event input
    ExtSvc=["ToolSvc", "AuditorSvc", "Gaudi::Monitoring::MessageSvcSink"],
    AuditAlgorithms=True,
)

AuditorSvc().Auditors.append(AlgTimingAuditor("TIMER"))
