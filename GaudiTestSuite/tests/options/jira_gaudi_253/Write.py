# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
####################################################################
# Produce a special DST file to trick IODataManager and expose
# bug #101513: Raw->Raw processing should not print an error
# https://savannah.cern.ch/bugs/?101513
####################################################################

from Configurables import Gaudi__RootCnvSvc as RootCnvSvc
from Configurables import GaudiPersistency
from Gaudi.Configuration import *

# Output setup
dst = OutputStream("RootDst")
dst.ItemList = ["/Event#999"]
dst.Output = "DATAFILE='PFN:jira_gaudi_253.dst'  SVC='Gaudi::RootCnvSvc' OPT='RECREATE'"

# Special hacked file catalog
f = open("jira_gaudi_253.xml", "w")
f.write(
    """<?xml version="1.0" encoding="UTF-8" standalone="no" ?>
<!DOCTYPE POOLFILECATALOG SYSTEM "InMemory">
<POOLFILECATALOG>
  <File ID="B0101513-0000-0000-0000-000000000000">
    <physical>
      <pfn filetype="ROOT" name="jira_gaudi_253.dst"/>
    </physical>
    <logical/>
  </File>
</POOLFILECATALOG>
"""
)
f.close()

FileCatalog(Catalogs=["xmlcatalog_file:jira_gaudi_253.xml"])

# Output Levels
# MessageSvc(OutputLevel=VERBOSE)
# IncidentSvc(OutputLevel=DEBUG)
# RootCnvSvc(OutputLevel=VERBOSE)

GaudiPersistency()

# Application setup
app = ApplicationMgr()
# - I/O
app.OutStream = [dst]
# - Algorithms
app.TopAlg = ["WriteAlg"]
# - Events
app.EvtMax = 1
app.EvtSel = "NONE"  # do not use any event input
app.HistogramPersistency = "NONE"
