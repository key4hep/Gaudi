#!/usr/bin/env python3
# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# ====================================================================
from Configurables import bug_34121__MyAlgorithm as MyAlgorithm
from Configurables import bug_34121__Tool as Tool

from Gaudi.Configuration import ApplicationMgr

tool = Tool(Double=-1)

alg = MyAlgorithm("Alg")
alg.addTool(tool, name="Tool")

ApplicationMgr(EvtSel="NONE", TopAlg=[alg])

# ====================================================================

import GaudiPython

app = GaudiPython.AppMgr()

t = app.tool(alg.Tool.getName())
for i in range(5):
    t.Double = i
    app.run(1)
