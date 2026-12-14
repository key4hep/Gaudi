# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from Gaudi.Configuration import AuditorSvc, importOptions

importOptions("test_purge2.opts")

AuditorSvc().Auditors += ["AlgTimingAuditor/TIMER"]
