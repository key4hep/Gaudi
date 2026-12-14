# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import pytest
from GaudiTesting import GaudiExeTest

# This test read dat in multithreaded mode, checking in particular that Streamers
# are still working properly in this mode. This was not the case originally


@pytest.mark.ctest_fixture_required("root_io_base")
@pytest.mark.shared_cwd("root_io")
class Test(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../../options/ROOT_IO/MTRead.py"]
    reference = "../refs/ROOT_IO/MTRead.yaml"
    environment = ["GAUDIAPPNAME=", "GAUDIAPPVERSION="]
