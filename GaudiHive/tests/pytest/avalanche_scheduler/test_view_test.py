# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class Test(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../../options/BasicViewTest.py"]
    timeout = 120
    # Lines can appear in different order so we check them one-by-one
    test_block1 = GaudiExeTest.find_reference_block(
        "A1                    INFO Running in whole event context"
    )
    test_block2 = GaudiExeTest.find_reference_block(
        "A2                    INFO Running in view view0"
    )
    test_block3 = GaudiExeTest.find_reference_block(
        "A2                    INFO Running in view view1"
    )
    test_block4 = GaudiExeTest.find_reference_block(
        "A3                    INFO Running in view view0"
    )
    test_block5 = GaudiExeTest.find_reference_block(
        "A3                    INFO Running in view view1"
    )
    test_block6 = GaudiExeTest.find_reference_block(
        "A4                    INFO Running in whole event context"
    )
