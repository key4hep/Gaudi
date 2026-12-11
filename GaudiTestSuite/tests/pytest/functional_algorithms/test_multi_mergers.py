# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestMultiMergers(GaudiExeTest):
    command = ["gaudirun.py", "../../../options/FunctionalAlgorithms/MultiMergers.py"]
    reference = "../refs/MultiMergers.yaml"
