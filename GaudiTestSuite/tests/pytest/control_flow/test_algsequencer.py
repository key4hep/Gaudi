# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestAlgSequencer(GaudiExeTest):
    command = ["gaudirun.py", "../../../options/ControlFlow/AlgSequencer.py"]
    reference = "../refs/ControlFlow/AlgSequencer.yaml"
