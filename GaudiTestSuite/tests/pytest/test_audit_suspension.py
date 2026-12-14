# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import configparser
import re

from GaudiTesting import GaudiExeTest


class TestAuditSuspension(GaudiExeTest):
    command = ["gaudirun.py", "../../options/AuditSuspension.py"]
    reference = "refs/AuditSuspension.yaml"

    def test_chrono_auditor(self, cwd):
        stats = configparser.ConfigParser()
        assert stats.read(cwd / "chrono-stats.ini")

        for alg in ("SingleSleepAlg", "DoubleSleepAlg"):
            execute = stats[f"{alg}:Execute"]
            active = stats[f"{alg}:ExecActive"]
            # execute time is greater or equal to active time since execute also includes the time spent in suspension
            assert float(execute["cpu_real_total"]) >= float(active["cpu_real_total"])

    def test_alg_timing_auditor(self, stdout):
        output = stdout.decode()
        for alg in ("SingleSleepAlg", "DoubleSleepAlg"):
            # Capture the printed total time and active total time from the TIMER row.
            # formatted like
            # TIMER INFO Algorithm | exec (ms) | count | total (s) | active (ms) | active total (s)
            match = re.search(
                rf"(?m)^TIMER\s+INFO\s+{alg}\s+\|\s*[-+.\deE]+\s*\|\s*\d+\s*\|\s*([-+.\deE]+)\s*\|\s*[-+.\deE]+\s*\|\s*([-+.\deE]+)\s*$",
                output,
            )
            assert match is not None
            # total time is greater or equal to active time since total also includes the time spent in suspension
            assert float(match[1]) >= float(match[2])
