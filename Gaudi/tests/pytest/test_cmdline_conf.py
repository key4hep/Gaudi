# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from conftest import OptParseTest


class Test(OptParseTest):
    command = [
        "gaudirun.py",
        "--dry-run",
        "--verbose",
        "--option",
        "MessageSvc().setFatal.append('AnotherAlg')",
    ]

    def options(self):
        from Gaudi.Configuration import MessageSvc

        MessageSvc().setDebug.append("AnAlgorithm")

    expected_dump = {
        "MessageSvc": {"setDebug": ["AnAlgorithm"], "setFatal": ["AnotherAlg"]}
    }
