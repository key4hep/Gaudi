# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class Test(GaudiExeTest):
    command = [
        "gaudirun.py",
        "-v",
        "../../../options/ROOT_IO/WriteAndReadHandleWhiteBoard.py",
    ]
    timeout = 30

    def options():
        from Configurables import ApplicationMgr, IncidentSvc, OutputStream
        from Configurables import Gaudi__TestSuite__ReadHandleAlg as ReadHandleAlg
        from Configurables import Gaudi__TestSuite__WriteHandleAlg as WriteHandleAlg

        from Gaudi.Configuration import WARNING

        ApplicationMgr(EvtMax=5000)
        # Extra registry entries expose concurrent reference writing if RootMini's
        # dependency on Writer is missing.
        WriteHandleAlg(
            "Writer",
            OutputLevel=WARNING,
            AdditionalOutputs=[f"/Event/Extra{i}" for i in range(31)],
        )
        ReadHandleAlg("Reader", OutputLevel=WARNING)
        OutputStream("RootMini", OutputLevel=WARNING)
        IncidentSvc(OutputLevel=WARNING)
