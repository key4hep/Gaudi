# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiConfig2 import Configurables as C
from GaudiConfig2 import mergeConfigs


def setUpAlgorithms():
    algorithms = [
        C.Gaudi.TestSuite.Counter.GaudiHistoAlgorithm(
            "SimpleCounterHistos", OutputLevel=3
        ),
    ]
    app = C.ApplicationMgr(TopAlg=algorithms)
    return algorithms + [app]


def configureTiming():
    return [C.AuditorSvc("AuditorSvc", Auditors=["ChronoAuditor"])]


def setFakeEvents(nevt):
    return [C.ApplicationMgr(EvtMax=nevt, EvtSel="NONE")]


def histogramWriting(filename):
    return [
        C.ApplicationMgr(HistogramPersistency="ROOT"),
        C.RootHistCnv.PersSvc("RootHistSvc", OutputFile=filename),
        C.HistogramSvc(
            "HistogramDataSvc",
            OutputLevel=2,
        ),
        C.Gaudi.Histograming.Sink.Root(),
    ]


def adjustLogLevels(config):
    config["ApplicationMgr"].TopAlg[0].OutputLevel = 2
    return config


def main(nevt=50000, outfile="histo-c2.root", OutputLevel=3):
    msgSvc = C.MessageSvc(OutputLevel=3)
    app = C.ApplicationMgr(MessageSvcType=msgSvc)
    msgSvcSink = C.Gaudi.Monitoring.MessageSvcSink(
        HistoStringsWidth=40, NamesToSave=["Prof.*", "Gauss.*"]
    )
    app.ExtSvc = [msgSvcSink]
    return adjustLogLevels(
        mergeConfigs(
            [app, msgSvc, msgSvcSink],
            setUpAlgorithms(),
            configureTiming(),
            setFakeEvents(nevt),
            histogramWriting(outfile),
        )
    )
