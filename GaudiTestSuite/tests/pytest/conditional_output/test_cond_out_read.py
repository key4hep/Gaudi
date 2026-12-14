# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import pytest
from GaudiTesting import GaudiExeTest


@pytest.mark.ctest_fixture_required("gauditestsuite.conditional_output.write")
@pytest.mark.shared_cwd("conditional_output")
class Test(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../../options/ConditionalOutput/Read.py"]
    reference = "../refs/conditional_output/read.yaml"
    environment = ["GAUDIAPPNAME=", "GAUDIAPPVERSION="]
