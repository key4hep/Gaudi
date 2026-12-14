# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class Test(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../../options/ViewIsolationTest.py"]
    timeout = 120
    reference = "../refs/ViewIsolationTest.yaml"
    environment = ["GAUDIAPPNAME=", "GAUDIAPPVERSION="]
