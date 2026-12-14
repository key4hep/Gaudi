# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestTest(GaudiExeTest):
    command = ["gaudirun.py", "--verbose"]

    def options(self):
        from GaudiPython import AppMgr

        AppMgr().run()

    returncode = 1

    def test_stderr(self, stderr):
        assert b"GaudiPython cannot be used in option files" in stderr
