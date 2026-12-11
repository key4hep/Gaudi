# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class Test(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../../options/ROOT_IO/Write630FwdCompat.py"]
    reference = "../refs/ROOT_IO/Write630FwdCompat.yaml"
    environment = ["GAUDIAPPNAME=", "GAUDIAPPVERSION="]
