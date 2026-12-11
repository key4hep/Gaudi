# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from Configurables import ApplicationMgr
from Configurables import Gaudi__TestSuite__OpenCLAlg as OpenCLAlg
from Gaudi.Configuration import DEBUG

alg = OpenCLAlg("OpenCLAlg", OutputLevel=DEBUG)

ApplicationMgr(TopAlg=[alg], EvtSel="NONE", EvtMax=5)
