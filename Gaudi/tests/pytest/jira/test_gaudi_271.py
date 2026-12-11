# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from pathlib import Path

from conftest import OptParseTest


class Test(OptParseTest):
    """
    https://its.cern.ch/jira/browse/GAUDI-271
    """

    environment = [
        f"JOBOPTSEARCHPATH={Path(__file__).parent.parent.parent/'pyjobopts'}",
    ]

    def options(self):
        from Gaudi.Configuration import importOptions, importUnits

        importUnits("units.opts")
        importOptions("GAUDI-271.opts")

    expected_dump = {"Test": {"Length": 10000}}
