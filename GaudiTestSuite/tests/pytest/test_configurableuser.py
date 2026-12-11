# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import NO_ERROR_MESSAGES, GaudiExeTest


class TestConfigurableUser(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../options/ConfigurableUser.py"]
    environment = [
        "JOBOPTSEARCHPATH=$ENV_PROJECT_SOURCE_DIR/GaudiTestSuite/options:$ENV_PROJECT_SOURCE_DIR/Gaudi/GaudiTestSuite/options"
    ]

    test_check_line = GaudiExeTest.find_reference_block(
        """
        ==== Configuration completed ====
        /***** Service ApplicationMgr/ApplicationMgr *******************************************************
        """
    )

    reference = {"messages_count": NO_ERROR_MESSAGES}
