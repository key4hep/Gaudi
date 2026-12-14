# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import pytest
from GaudiTesting import GaudiExeTest


@pytest.mark.ctest_fixture_required("root_io_base")
@pytest.mark.shared_cwd("root_io")
class Test(GaudiExeTest):
    command = [
        "gaudirun.py",
        "-v",
        "../../../options/FunctionalAlgorithms/SelectTracks.py",
    ]

    def test_stdout(self, stdout):
        assert (
            b"Gaudi::TestSuit...    INFO extracted 49546 tracks in 2000 events"
            in stdout
        )
