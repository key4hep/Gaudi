# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class Test74981(GaudiExeTest):
    """
    https://its.cern.ch/jira/browse/GAUDI-364
    """

    command = ["gaudirun.py"]
    returncode = 1

    def options(self):
        from Configurables import ApplicationMgr, DataOnDemandSvc, EventDataSvc
        from Configurables import GaudiTesting__GetDataObjectAlg as GetDataObjectAlg

        dod = DataOnDemandSvc(
            UsePreceedingPath=True,
            AlgMap={"MissingObject": "NoAlgorithm"},
            PreInitialize=True,
        )

        alg = GetDataObjectAlg()
        alg.Paths = ["MissingObject"]

        ApplicationMgr(TopAlg=[alg], ExtSvc=[dod], EvtSel="NONE", EvtMax=1)

        EventDataSvc().EnableFaultHandler = True

    def test_check_line(self, stdout):
        expected = b"ERROR Unable to initialize Service: DataOnDemandSvc"
        assert expected in stdout
