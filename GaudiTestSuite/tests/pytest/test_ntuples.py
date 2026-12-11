# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import pytest
from GaudiTesting import GaudiExeTest


@pytest.mark.ctest_fixture_setup("gauditestsuite.ntuples")
@pytest.mark.shared_cwd("ntuples")
class Test(GaudiExeTest):
    command = ["Gaudi.exe", "../../options/NTuples.opts"]
    reference = "refs/NTuples.yaml"
