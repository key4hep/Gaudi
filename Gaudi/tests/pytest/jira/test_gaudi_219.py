# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from pathlib import Path

from conftest import OptParseTest


class Test(OptParseTest):
    """
    https://its.cern.ch/jira/browse/GAUDI-219
    """

    environment = [
        f"JOBOPTSEARCHPATH={Path(__file__).parent.parent.parent/'pyjobopts'}",
        "TESTOPTS=test1.opts",
    ]

    def options(self):
        from Gaudi.Configuration import importOptions

        importOptions("$TESTOPTS")

    expected_dump = {
        "MessageSvc": {"OutputLevel": 2},
        "myAlg.myTool": {"Bool": True, "Int": 10},
    }
