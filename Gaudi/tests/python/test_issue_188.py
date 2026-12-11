# SPDX-FileCopyrightText: 2021 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
def config():
    from Configurables import ApplicationMgr
    from GaudiConfig2 import Configurables as C

    ApplicationMgr(AppName="Test")
    app = C.ApplicationMgr(AppVersion="v100r100")
    return [app]
