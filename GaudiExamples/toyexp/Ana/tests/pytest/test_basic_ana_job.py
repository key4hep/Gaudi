# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from pathlib import Path

import pytest
from GaudiTesting import GaudiExeTest

TOYEXP = Path(__file__).parents[3]
SIM_JOB = TOYEXP / "Sim" / "basic_sim_job.py"
RECO_JOB = TOYEXP / "Reco" / "basic_reco_job.py"
ANA_JOB = TOYEXP / "Ana" / "basic_ana_job.py"
OPTIONS_100 = TOYEXP / "options" / "100_events.yaml"
OPTIONS_1000 = TOYEXP / "options" / "1000_events.yaml"

# the full (reduced) chain: simulation -> reconstruction -> analysis
CHAIN = " && ".join(
    f"gaudiexec {job}:{func} {OPTIONS_100}"
    for job, func in [
        (SIM_JOB, "gen_elastic"),
        (RECO_JOB, "reco"),
    ]
)


@pytest.mark.shared_cwd("toyexp_chain")
class TestBasicAnaJob(GaudiExeTest):
    command = ["bash", "-c", f"{CHAIN} && gaudiexec {ANA_JOB}:ana_tracks {OPTIONS_100}"]

    def test_counters(self, stdout: bytes):
        text = stdout.decode()
        assert "tracks per event" in text
        assert "digits per track" in text


@pytest.mark.shared_cwd("toyexp_chain")
class TestReadPastEnd(GaudiExeTest):
    """Reading more events than stored must be a clean error, not a crash."""

    command = [
        "bash",
        "-c",
        f"{CHAIN} && gaudiexec {ANA_JOB}:ana_tracks {OPTIONS_1000}",
    ]
    returncode = 6

    def test_stdout(self, stdout: bytes):
        assert "out of range" in stdout.decode()

    def test_stderr(self, stderr: bytes):
        pass
