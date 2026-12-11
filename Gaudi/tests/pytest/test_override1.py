# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from pathlib import Path

from conftest import OptParseTest


class Test(OptParseTest):
    environment = [
        f"JOBOPTSEARCHPATH={Path(__file__).parent.parent / 'pyjobopts'}",
    ]

    options = """
    MessageSvc.OutputLevel = 123;
    #include "override.py"
    MessageSvc.OutputLevel = 123;
    """

    def test_options(self, options_dump):
        assert options_dump["MessageSvc"]["OutputLevel"] == 123
