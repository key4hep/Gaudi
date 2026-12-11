# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import pytest
from GaudiTesting import GaudiExeTest


@pytest.mark.ctest_fixture_required("gaudihive.whiteboard.write")
@pytest.mark.shared_cwd("GaudiHive")
class Test(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../../options/ReadAndWriteWhiteBoard.py"]
    timeout = 120
