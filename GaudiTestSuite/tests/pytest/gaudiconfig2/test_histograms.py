# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestHistograms(GaudiExeTest):
    command = ["gaudirun.py", "GaudiTestSuite.TestConfig2:main"]
    reference = "../refs/config2/Histograms.yaml"
