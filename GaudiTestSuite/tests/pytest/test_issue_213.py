# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import json

from GaudiTesting import GaudiExeTest


def config():
    # use a ConfigurableUser specialization
    from Configurables import GaudiTestSuiteCommonConf

    GaudiTestSuiteCommonConf(DummyEvents=42)

    # no GaudiConfig2 configurables to add


class Test(GaudiExeTest):
    """
    Run gaudirun.py with a Python option function that instantiates
    a ConfigurableUser specialization.

    See https://gitlab.cern.ch/gaudi/Gaudi/-/issues/213
    """

    opts_dump = "opts.json"
    command = ["gaudirun.py", "-n", "-o", opts_dump, f"{__file__}:config"]

    def test_opts_dump(self, cwd):
        opts_path = cwd / self.opts_dump
        assert opts_path.exists()

        with opts_path.open() as f:
            opts = json.load(f)
        assert opts["ApplicationMgr.EvtMax"] == "42"
