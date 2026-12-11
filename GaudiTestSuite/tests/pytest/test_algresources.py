# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import re

from GaudiTesting import GaudiExeTest


class TestReEntAlg(GaudiExeTest):
    command = ["gaudirun.py", "../../options/ReEntAlgResources.py"]

    def test_stdout(self, stdout):
        expected = r"ReEntAlg\s*INFO Maximum number of concurrent executions: 2"
        assert re.search(expected, stdout.decode())
