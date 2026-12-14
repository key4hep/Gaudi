# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class Test(GaudiExeTest):
    command = ["gaudirun.py", "../../../options/ConditionsStallTest.py"]
    timeout = 60
    returncode = 1

    def test_stdout(self, stdout):
        expected = b"AlgA (2), w/ decision: UNDEFINED(-1), in state: CONTROLREADY"
        assert expected in stdout, "no signature of conditions stall detection found"
