# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class Test(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../../options/AvalancheSchedulerErrorTest.py"]
    timeout = 600

    test_block1 = GaudiExeTest.find_reference_block(
        """
        [ slot: 7, event: 7 ]:

        ERROR alg(s): A3
        """
    )

    test_block2 = GaudiExeTest.find_reference_block(
        """
        HiveSlimEventLoopMgr                    ERROR Failed event detected on s: 7  e: 7
        """
    )
