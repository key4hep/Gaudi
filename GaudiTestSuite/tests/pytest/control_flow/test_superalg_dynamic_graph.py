# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from ControlFlowTestValidator import preprocessor
from GaudiTesting import GaudiExeTest


class TestSuperAlgDynamicGraph(GaudiExeTest):
    command = ["gaudirun.py", "../../..//options/ControlFlow/SuperAlgDynamicGraph.py"]
    reference = "../refs/ControlFlow/SuperAlgDynamicGraph.yaml"
    preprocessor = preprocessor
