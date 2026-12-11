# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import json

from GaudiTesting import GaudiExeTest

PAYLOAD = {
    "enabled": True,
    "items": [1, None, "value"],
    "nested": {"threshold": 2.5},
}


def config():
    from GaudiConfig2 import Configurables as C

    algorithm = C.JSONPropertyAlg(JSON=PAYLOAD)
    return [
        C.ApplicationMgr(EvtMax=0, EvtSel="NONE", TopAlg=[algorithm]),
        algorithm,
    ]


class TestJSONProperty(GaudiExeTest):
    opts_dump = "opts.json"
    command = ["gaudirun.py", f"{__file__}:config", "-o", opts_dump]

    def test_python_value_reaches_job_options(self, cwd):
        with (cwd / self.opts_dump).open() as stream:
            options = json.load(stream)

        assert json.loads(options["JSONPropertyAlg.JSON"]) == PAYLOAD
