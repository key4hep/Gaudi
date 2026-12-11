# SPDX-FileCopyrightText: 2026 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import csv
import subprocess

from GaudiTesting import GaudiExeTest


class TestNVTXAudit(GaudiExeTest):
    output = "NVTXAudit"
    command = [
        "nsys",
        "profile",
        "--trace=nvtx",
        "-o",
        output,
        "gaudirun.py",
        "../../../GaudiCUDA/tests/options/NVTXAudit.py",
    ]

    def test_written_ranges(self, cwd):
        stats_command = [
            "nsys",
            "stats",
            f"{self.output}.nsys-rep",
            "--report=nvtx_sum",
            "--format=csv",
            f"--output={self.output}",
        ]
        subprocess.run(stats_command, cwd=cwd, check=True)
        ranges = {}

        with (cwd / f"{self.output}_nvtx_sum.csv").open(newline="") as f:
            reader = csv.DictReader(f)
            for row in reader:
                ranges[row["Range"]] = int(row["Instances"])

        number_of_events = 4

        for alg in ["Sequencer", "InnerAlg1", "InnerAlg2", "OuterAlg"]:
            assert ranges[f"Gaudi:{alg}:Start"] == 1
            assert ranges[f"Gaudi:{alg}:Initialize"] == 1
            assert ranges[f"Gaudi:{alg}:Execute"] == number_of_events
            assert ranges[f"Gaudi:{alg}:Finalize"] == 1
            assert ranges[f"Gaudi:{alg}:Stop"] == 1
