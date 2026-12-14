# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestInitLoopCheckOn(GaudiExeTest):
    command = ["gaudirun.py"]
    environment = [
        "JOBOPTSEARCHPATH=$ENV_PROJECT_SOURCE_DIR/GaudiTestSuite/options:$ENV_PROJECT_SOURCE_DIR/Gaudi/GaudiTestSuite/options"
    ]
    returncode = 1

    options = """
        #include "Common.opts"
        ApplicationMgr.TopAlg = { "LoopAlg" };
        """

    test_check_line = GaudiExeTest.find_reference_block(
        """
        ServiceManager       ERROR Initialization loop detected when creating service "ServiceB"
        """
    )
