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

import pytest
from GaudiTesting import GaudiExeTest

TOYEXP = Path(__file__).parents[3]
SIM_JOB = TOYEXP / "Sim" / "basic_sim_job.py"
RECO_JOB = TOYEXP / "Reco" / "basic_reco_job.py"
ANA_JOB = TOYEXP / "Ana" / "basic_ana_job.py"

# the full (reduced) chain: simulation -> reconstruction -> analysis
CHAIN = " && ".join(
    f"gaudirun.py {job}:{func}"
    for job, func in [
        (SIM_JOB, "gen_elastic_100"),
        (RECO_JOB, "reco_100"),
    ]
)


@pytest.mark.shared_cwd("toyexp_chain")
class TestBasicAnaJob(GaudiExeTest):
    command = ["bash", "-c", f"{CHAIN} && gaudirun.py {ANA_JOB}:ana_tracks_100"]

    def test_counters(self, stdout: bytes):
        text = stdout.decode()
        assert "tracks per event" in text
        assert "digits per track" in text


@pytest.mark.shared_cwd("toyexp_chain")
class TestReadPastEnd(GaudiExeTest):
    """Reading more events than stored must be a clean error, not a crash."""

    command = ["bash", "-c", f"{CHAIN} && gaudirun.py {ANA_JOB}:ana_tracks_1000"]
    returncode = 6

    def test_stdout(self, stdout: bytes):
        assert "out of range" in stdout.decode()

    def test_stderr(self, stderr: bytes):
        pass
