# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from pathlib import Path

from conftest import OptParseTest


class Test(OptParseTest):
    environment = [
        f"JOBOPTSEARCHPATH={Path(__file__).parent.parent / 'pyjobopts'}",
    ]

    command = ["gaudirun.py", "--dry-run", "--verbose", "reference.py"]

    expected_dump = {
        "MyAlg": {
            "Cut": 20.0,
            "File": "C:\\something\\vXrY\\filename",
            "Tool1": "ThisTool",
            "Tool2": "MyToolType/MyToolType",
        },
        "MyAlg.MyTool": {
            "Cut": 20.0,
            "WhichFile": "C:\\something\\vXrY\\filename",
            "WhichTool1": "ThisTool",
            "WhichTool2": "MyToolType/MyToolType",
        },
    }
