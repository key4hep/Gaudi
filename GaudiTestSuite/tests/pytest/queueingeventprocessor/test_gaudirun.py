# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestGaudiRun(GaudiExeTest):
    command = [
        "gaudirun.py",
        "--application",
        "Gaudi::TestSuite::QueueingApplication",
        "../../options/QueueingEventProcessorExample.opts",
    ]
    reference = "../refs/QueueingEventProcessor/gaudirun.yaml"
