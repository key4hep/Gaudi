# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from Gaudi.Configuration import ApplicationMgr
from Configurables import Gaudi__TestSuite__FSMCallbackTestAlgo as FSMCallbackTestAlgo

alg = FSMCallbackTestAlgo("CallBackTestAlgo")
app = ApplicationMgr(EvtMax=5, EvtSel="NONE", TopAlg=[alg])
