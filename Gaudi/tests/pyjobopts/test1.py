# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from Gaudi.Configuration import WARNING, ApplicationMgr, MessageSvc, log

log.info(" === This is 'test1.py' === ")

MessageSvc().OutputLevel = WARNING

ApplicationMgr().TopAlg += [str(x) for x in range(10)]
