# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import re
from pathlib import Path

from conftest import OptParseTest


class Test(OptParseTest):
    environment = [
        f"JOBOPTSEARCHPATH={Path(__file__).parent.parent / 'pyjobopts'}",
    ]

    command = ["gaudirun.py", "--dry-run", "--verbose", "main.opts"]

    expected_dump = {
        "ApplicationMgr": {
            "TopAlg": ["0", "1", "2", "3", "4", "5", "6", "7", "8", "9"]
        },
        "MessageSvc": {"OutputLevel": 4},
        "myAlg": {"Dict": {"a": 1, "b": 2}},
        "myAlg.myTool": {"Int": 10, "Bool": True},
        "mySvc": {"List": ["a", "c"], "Bool": True},
    }

    def test_warning(self, stdout):
        assert re.search(
            r"WARNING: file '.*test1.opts' already included, ignored", stdout.decode()
        ), "missing expected warning"
