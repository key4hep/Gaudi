# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
####################################################################
# Trick the IODataManager to expose bug #101513:
#   Raw->Raw processing should not print an error
# https://savannah.cern.ch/bugs/?101513
####################################################################

import shutil

from Configurables import FileRecordDataSvc
from Configurables import Gaudi__RootCnvSvc as RootCnvSvc
from Configurables import GaudiPersistency, ReadAlg, ReadTES
from Gaudi.Configuration import *

shutil.copy("jira_gaudi_253.dst", "B0101513-0000-0000-0000-000000000000")

# I/O
GaudiPersistency()
FileCatalog(Catalogs=[])
esel = EventSelector(PrintFreq=50, FirstEvent=1)
esel.Input = [
    "DATAFILE='PFN:B0101513-0000-0000-0000-000000000000'  SVC='Gaudi::RootEvtSelector' OPT='READ'"
]

# Application setup
app = ApplicationMgr()
# - Algorithms
app.TopAlg = []
# - Events
app.EvtMax = 1
app.HistogramPersistency = "NONE"

# RootCnvSvc(OutputLevel=VERBOSE)
# ChronoStatSvc(OutputLevel=WARNING)
# SequencerTimerTool(OutputLevel=WARNING)
# MessageSvc(OutputLevel=VERBOSE)
