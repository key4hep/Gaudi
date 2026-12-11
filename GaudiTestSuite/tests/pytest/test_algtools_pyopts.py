# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestAlgToolsPyOpts(GaudiExeTest):
    command = ["gaudirun.py", "../../options/AlgTools.py"]
    reference = "refs/AlgTools_pyopts.yaml"
