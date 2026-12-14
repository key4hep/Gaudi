# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
####################################################################
# Write a DST and a miniDST, including File Summary Records
####################################################################

from Configurables import Gaudi__TestSuite__MultiInput__ReadAlg as ReadAlg
from Configurables import GaudiPersistency
from Gaudi.Configuration import *

# I/O
GaudiPersistency()
esel = EventSelector()
esel.Input = ["DATAFILE='PFN:MI_Base.dst'  SVC='Gaudi::RootEvtSelector' OPT='READ'"]
FileCatalog(Catalogs=["xmlcatalog_file:MultiInput.xml"])
# Algorithms
evtAlgs = Gaudi__Sequencer(
    "EventAlgs", Members=[ReadAlg(AddressesFile="addresses.txt", OutputLevel=DEBUG)]
)

# Application setup
app = ApplicationMgr()
# - Algorithms
app.TopAlg = [evtAlgs]
# - Events
app.EvtMax = 100
app.HistogramPersistency = "NONE"
