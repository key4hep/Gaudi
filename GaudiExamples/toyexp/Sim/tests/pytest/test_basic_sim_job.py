#####################################################################################
# (c) Copyright 2024-2026 CERN for the benefit of the LHCb and ATLAS collaborations #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                            #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################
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
