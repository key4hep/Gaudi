# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestAnyData(GaudiExeTest):
    command = ["gaudirun.py"]
    reference = "refs/anydata.yaml"

    def options(self):
        from Configurables import (
            AnyDataGetAlgorithm_Int,
            AnyDataGetAlgorithm_VectorInt,
            AnyDataPutAlgorithm,
            ApplicationMgr,
            EvtDataSvc,
        )

        EvtDataSvc("EventDataSvc").RootCLID = 1
        EvtDataSvc("EventDataSvc").RootName = "/Event"
        EvtDataSvc("EventDataSvc").ForceLeaves = True

        pa = AnyDataPutAlgorithm()
        ga1 = AnyDataGetAlgorithm_Int(Location="TestAnyData/One")
        ga2 = AnyDataGetAlgorithm_VectorInt(Location="TestAnyData/Two")
        app = ApplicationMgr(TopAlg=[pa, ga1, ga2], EvtSel="NONE", EvtMax=2)  # noqa: F841
