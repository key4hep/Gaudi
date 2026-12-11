# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# Write a dummy DST-like file.

from Configurables import Gaudi__TestSuite__MultiInput__DumpAddress as DumpAddress
from Configurables import Gaudi__TestSuite__MultiInput__WriteAlg as WriteAlg
from Configurables import GaudiPersistency, ReadTES
from Gaudi.Configuration import *

# Enable basic persistency-related settings
GaudiPersistency()

out = OutputStream()
out.ItemList = ["/Event#999"]
out.Output = "DATAFILE='PFN:MI_Ext.dst' SVC='Gaudi::RootCnvSvc' OPT='RECREATE'"

FileCatalog(Catalogs=["xmlcatalog_file:MultiInput.xml"])

app = ApplicationMgr()
# - I/O
app.OutStream += [out, DumpAddress(OutputFile="addresses.txt", ObjectPath="Tracks")]
# - Algorithms
app.TopAlg = [WriteAlg(RandomSeeds=[1, 2, 3, 4])]
# - Events
app.EvtMax = 100
app.EvtSel = "NONE"  # do not use any event input
app.HistogramPersistency = "NONE"
