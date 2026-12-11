# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestSlimEventLoopScheduledStop(GaudiExeTest):
    command = ["gaudirun.py", "../../../options/SlimEventLoopScheduledStop.py"]
    reference = "../refs/SlimEventLoopScheduledStop.yaml"
    timeout = 120
    returncode = 4
