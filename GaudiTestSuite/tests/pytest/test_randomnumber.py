# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestRandomNumbers(GaudiExeTest):
    command = ["Gaudi.exe", "../../options/RandomNumber.opts"]
    reference = "refs/RandomNumber.yaml"
