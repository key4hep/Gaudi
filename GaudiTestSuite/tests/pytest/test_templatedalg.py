# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestTemplatedAlg(GaudiExeTest):
    command = ["Gaudi.exe", "../../options/TemplatedAlg.opts"]
    reference = "refs/TemplatedAlg.yaml"
