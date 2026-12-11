# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# ///////////////////////////////////////////////////////////
# Job Options File in Python

# ruff: noqa

theApp.DLLs = ["RootHistCnv", "HbookCnv", "GaudiAud"]
theApp.TopAlg = ["RandomNumberAlg"]

# Set output level threshold (2=DEBUG, 3=INFO, 4=WARNING, 5=ERROR, 6=FATAL )
MessageSvc = Service("MessageSvc")
MessageSvc.OutputLevel = 3

# --------------------------------------------------------------
# Event related parameters
# --------------------------------------------------------------
theApp.EvtMax = 100
theApp.EvtSel = "NONE"

# --------------------------------------------------------------
# Other Service Options
# --------------------------------------------------------------
# Histogram output file
theApp.HistogramPersistency = "ROOT"

HPSvc = Service("RootHistCnv::PersSvc/HistogramPersistencySvc")
HPSvc.OutputFile = "histo.root"
NTSvc = Service("NTupleSvc")
NTSvc.Output = ["FILE1 DATAFILE='NTuple.root' OPT='NEW' TYP='ROOT'"]

theApp.run(theApp.EvtMax)
theApp.exit()
