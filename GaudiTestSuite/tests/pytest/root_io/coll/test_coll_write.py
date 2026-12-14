# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import pytest
from GaudiTesting import GaudiExeTest


@pytest.mark.ctest_fixture_required("root_io_base")
@pytest.mark.ctest_fixture_setup("root_io_coll")
@pytest.mark.shared_cwd("root_io")
class Test(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../../../options/ROOT_IO/CollWrite.py"]
    reference = "../../refs/ROOT_IO/CollWrite.yaml"
    environment = ["GAUDIAPPNAME=", "GAUDIAPPVERSION="]
