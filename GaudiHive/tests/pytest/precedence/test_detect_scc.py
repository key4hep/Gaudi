# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class Test(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../../options/DetectSCCinDF.py"]
    timeout = 120
    returncode = 1

    test_signature = GaudiExeTest.find_reference_block(
        """
        PrecedenceSvc        ERROR   Strongly connected components found in DF realm:
         o [lowlink:3] | CycledAlg1 | CycledAlg3 | CycledAlg2 |
        """
    )
