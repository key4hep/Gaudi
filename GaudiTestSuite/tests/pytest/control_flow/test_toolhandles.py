# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest
from GaudiTesting.preprocessors import SortGroupOfLines, normalizeTestSuite


class TestToolHandles(GaudiExeTest):
    command = ["gaudirun.py", "../../../options/ToolHandles.py"]
    reference = "../refs/ToolHandles.yaml"
    preprocessor = preprocessor = normalizeTestSuite + SortGroupOfLines(
        r"^THData.*INFO executing"
    )
