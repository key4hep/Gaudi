# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import re

from GaudiTesting import GaudiExeTest


class TestTiming(GaudiExeTest):
    command = ["gaudirun.py", "../../options/Timing.py"]

    def test_stdout(self, stdout):
        expected = (
            r"Timing\s+SUCCESS\s+The timing is \(in us\)\s*\n"
            + r"\|\s*\|\s*#\s*\|\s*Total\s*\|\s*Mean\+-RMS\s*\|\s*Min/Max\s*\|\s*\n"
            + r"\|\s*\(1U\)\s*\|\s*\d*\s*\|(?:[-+.\deE /]+\|){3}\s*\n"
            + r"\|\s*\(2U\)\s*\|\s*\d*\s*\|(?:[-+.\deE /]+\|){3}\s*\n"
            + r"\|\s*\(3U\)\s*\|\s*\d*\s*\|(?:[-+.\deE /]+\|){3}\s*\n"
        )

        assert re.search(expected, stdout.decode())
