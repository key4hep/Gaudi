# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class Test(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../../options/SubSlotException.py"]

    @classmethod
    def update_env(cls, env):
        super().update_env(env)
        # this is to prevent GaudiException to print a stack trace (it confuses the test)
        if "ENABLE_BACKTRACE" in env:
            del env["ENABLE_BACKTRACE"]

    timeout = 120
    reference = "../refs/ViewExceptionTest.yaml"
    returncode = 6
    environment = ["GAUDIAPPNAME=", "GAUDIAPPVERSION="]
