# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from Configurables import Gaudi__TestSuite__TestObjectVersion__CreateObject as CO
from Configurables import Gaudi__TestSuite__TestObjectVersion__UseObject as UO
from Gaudi.Configuration import ApplicationMgr

ApplicationMgr(TopAlg=[CO(), UO()], EvtSel="NONE", EvtMax=1)
