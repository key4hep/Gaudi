# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestAlgTypeAliases(GaudiExeTest):
    command = ["gaudirun.py"]
    reference = "refs/AlgTypeAliases.yaml"

    def options(self):
        from Configurables import ApplicationMgr

        app = ApplicationMgr(EvtSel="NONE", EvtMax=4)

        app.TopAlg = ["HelloWorld/HW1", "unalias:HelloWorld/HW2"]

        app.AlgTypeAliases["HelloWorld"] = "SubAlg"
