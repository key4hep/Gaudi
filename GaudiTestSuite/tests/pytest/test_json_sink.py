# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestCounterAlg(GaudiExeTest):
    command = ["gaudirun.py", "../../options/CounterAlg.py"]
    reference = "refs/JSONSink.yaml"

    def options(self):
        from Configurables import ApplicationMgr
        from Configurables import Gaudi__Monitoring__JSONSink as JSONSink

        ApplicationMgr().ExtSvc += [
            JSONSink(
                FileName="CounterAlg.json",
                TypesToSave=["statentity", "counter:.*"],
            ),
        ]

    def test_validate_json(self, monkeypatch):
        monkeypatch.chdir(self.cwd)
        self.validate_json_with_reference(
            "CounterAlg.json", "refs/JSONSink-counters-ref.json"
        )
