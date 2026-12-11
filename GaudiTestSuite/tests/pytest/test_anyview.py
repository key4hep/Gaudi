# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestAnyView(GaudiExeTest):
    command = ["gaudirun.py"]
    reference = "refs/anyview.yaml"

    def options(self):
        from Configurables import (
            EvtDataSvc,
            GetIntView,
            GetStringView,
            ProduceIntView,
            ProduceStringView,
        )

        from Gaudi.Configuration import ApplicationMgr

        EvtDataSvc("EventDataSvc").RootCLID = 1
        EvtDataSvc("EventDataSvc").RootName = "/Event"
        EvtDataSvc("EventDataSvc").ForceLeaves = True
        app = ApplicationMgr(  # noqa: F841
            TopAlg=[
                ProduceStringView(),
                ProduceIntView(),
                GetStringView(),
                GetIntView(),
            ],
            EvtSel="NONE",
            EvtMax=2,
        )
