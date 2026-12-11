# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from pathlib import Path

from GaudiTesting import GaudiExeTest

TOYEXP = Path(__file__).parents[3]
JOB = TOYEXP / "Sim" / "basic_sim_job.py"
OPTIONS = TOYEXP / "options" / "100_events.yaml"


class TestBasicSimJob(GaudiExeTest):
    command = ["gaudiexec", f"{JOB}:gen_elastic", str(OPTIONS)]

    def test_output(self, cwd):
        import ROOT

        f = ROOT.TFile.Open(str(cwd / "sim_output.root"))
        try:
            tree = f.Get("events")
            assert tree.GetEntries() == 100
        finally:
            f.Close()
