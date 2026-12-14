#!/usr/bin/env gaudirun.py
# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0

# ============================================================================
from Configurables import GaudiTestSuiteCommonConf
from Gaudi.Configuration import *

GaudiTestSuiteCommonConf()
# ============================================================================
# @file
#  Simple file to run GaudiTestSuite::TimingAlg example
#  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
#  @author Marco CLEMENCIC Marco.Clemencic@cern.ch
#  @date 2008-05-13
# ============================================================================
app = ApplicationMgr()
# app.ExtSvc += [ "RndmGenSvc" ]
app.TopAlg = ["GaudiTestSuite::TimingAlg/Timing"]
app.EvtSel = "NONE"  # do not use any event input
app.EvtMax = 400
# ============================================================================
# The END
# ============================================================================
