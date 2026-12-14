# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from pathlib import Path

from conftest import OptParseTest


class Test(OptParseTest):
    environment = [
        f"JOBOPTSEARCHPATH={Path(__file__).parent.parent / 'pyjobopts'}",
    ]

    command = ["gaudirun.py", "--dry-run", "--verbose", "configurable_to_str.py"]

    expected_dump = {
        "Algorithm1": {"Service": "MySvc/JustAName"},
        "Algorithm2": {"Members": ["HelloWorld", "MyAlg/Algorithm1"]},
        "Algorithm3": {
            "Members": ["MyAlg/Algorithm1", "HelloWorld", "MyAlg/Algorithm2"]
        },
        "JustAName": {"OutputLevel": 1},
        "MessageSvc": {"OutputLevel": 3},
    }
