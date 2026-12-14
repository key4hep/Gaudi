# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestIssue301(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../data/issue-301/options.py"]
    returncode = 16

    def test_stderr(self):
        # ignore stderr
        pass
