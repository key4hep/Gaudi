# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from pathlib import Path

from GaudiTesting import GaudiExeTest


class Test(GaudiExeTest):
    environment = [
        f"JOBOPTSEARCHPATH={Path(__file__).parent.parent / 'pyjobopts'}",
        # Disable colored tracebacks in Python 3.14+ to get predictable output
        "PYTHON_COLORS=0",
    ]

    command = ["gaudirun.py", "--dry-run", "--verbose", "main_err.py"]
    returncode = 1

    def test_stderr(conf, stderr):
        expected_error = b"AttributeError: Configurable 'MessageSvc' does not have property 'IDontHaveIt'"
        assert expected_error in stderr
