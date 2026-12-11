# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestCustomIncidentAlg(GaudiExeTest):
    command = ["gaudirun.py", "-v"]
    returncode = 16

    def options(self):
        from Configurables import ApplicationMgr, GaudiPersistency
        from Configurables import GaudiTesting__CustomIncidentAlg as cia

        GaudiPersistency()

        app = ApplicationMgr(  # noqa: F841
            TopAlg=[cia(EventCount=3, Incident="CorruptedInputFile")],
            EvtSel="NONE",
            EvtMax=5,
        )
