# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestGaudiExe(GaudiExeTest):
    command = [
        "Gaudi.exe",
        "--application",
        "Gaudi::TestSuite::QueueingApplication",
        "../../options/QueueingEventProcessorExample.opts",
    ]
    reference = "../refs/QueueingEventProcessor/gaudi_exe.yaml"
