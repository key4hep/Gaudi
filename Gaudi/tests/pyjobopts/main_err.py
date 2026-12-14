# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from Gaudi.Configuration import INFO, MessageSvc, importOptions

MessageSvc().OutputLevel = INFO

importOptions("test_err.opts")
