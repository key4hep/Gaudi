# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import pytest
from GaudiTesting import GaudiExeTest


@pytest.mark.ctest_fixture_required("new_input_write")
@pytest.mark.shared_cwd("new_root_io")
class Test(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../../options/ROOT_IO/NewInputRead.py"]
    reference = "../refs/ROOT_IO/NewInputRead.yaml"
    environment = ["GAUDIAPPNAME=", "GAUDIAPPVERSION="]
