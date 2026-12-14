# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestCustomAppFromPython(GaudiExeTest):
    command = [
        "gaudirun.py",
        "-v",
        "--application=Test::CustomApp",
        "../../options/CustomAppFromOptions.py",
    ]
    environment = [
        "ROOT_INCLUDE_PATH=$ENV_PROJECT_SOURCE_DIR/GaudiKernel/include:$ENV_PROJECT_SOURCE_DIR/GaudiPluginService/include:$ROOT_INCLUDE_PATH"
    ]

    test_check_line = GaudiExeTest.find_reference_block(
        """
        === Custom Application ===
        """
    )
