# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestConditionsAccess(GaudiExeTest):
    command = ["gaudirun.py"]
    reference = "refs/ConditionsAccess.yaml"

    def options(self):
        from Configurables import ApplicationMgr
        from Configurables import Gaudi__TestSuite__Conditions__UserAlg as UA

        ApplicationMgr(
            EvtSel="NONE",
            EvtMax=5,
            TopAlg=[
                UA("ConditionsUser1"),
                UA("ConditionsUser2", MyCondition="another/key"),
            ],
        )
