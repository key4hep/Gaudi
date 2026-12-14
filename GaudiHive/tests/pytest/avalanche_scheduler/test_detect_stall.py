# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class Test(GaudiExeTest):
    command = ["gaudirun.py", "../../../options/detectSimpleStall.py"]
    timeout = 60
    returncode = 1

    def test_stdout(self, stdout):
        expected = b"*** Stall detected, event context:"
        assert expected in stdout, "no signature of stall detection found"
