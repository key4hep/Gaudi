# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# --------------------------------------------------------------
# PartPropSvc Service options
# --------------------------------------------------------------
from PartPropSvc.PartPropSvcConf import PartPropSvc

ServiceMgr += PartPropSvc()  # noqa: F821 (ATLAS/athena-specific global)
PartPropSvc.InputFile = "PDGTABLE.MeV=PDG"

# --------------------------------------------------------------
