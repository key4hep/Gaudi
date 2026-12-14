# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestExtendedProperties2(GaudiExeTest):
    command = ["../../scripts/ExtendedProperties2.py"]
    environment = [
        "ROOT_INCLUDE_PATH=$ENV_PROJECT_SOURCE_DIR/GaudiKernel/include:$ROOT_INCLUDE_PATH"
    ]
