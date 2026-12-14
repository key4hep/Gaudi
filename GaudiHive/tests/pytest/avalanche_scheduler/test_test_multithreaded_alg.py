# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class Test(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../../options/testMultithreadedAlg.py"]
    timeout = 180

    test_block = GaudiExeTest.find_reference_block("""
        A1                   DEBUG CPUCrunch complete in TBB parallel for block 4 to 5
        """)
