# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestSlimEventLoopExitWhenFailure(GaudiExeTest):
    command = ["gaudirun.py", "../../../options/SlimExitWithFailure.py"]
    timeout = 30
    returncode = 1
