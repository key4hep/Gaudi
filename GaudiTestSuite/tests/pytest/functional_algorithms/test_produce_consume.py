# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestProduceConsume(GaudiExeTest):
    command = ["gaudirun.py", "../../../options/FunctionalAlgorithms/ProduceConsume.py"]
    reference = "../refs/ProduceConsume.yaml"
