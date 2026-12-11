# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import pytest
from GaudiTesting import GaudiExeTest


@pytest.mark.ctest_fixture_required("gauditestsuite.multi_input.prepare_base")
@pytest.mark.ctest_fixture_required("gauditestsuite.multi_input.prepare_ext")
@pytest.mark.shared_cwd("multi_input")
class Test(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../../options/MultiInput/Read.py"]
    reference = "../refs/MultiInput/Read.yaml"
    environment = ["GAUDIAPPNAME=", "GAUDIAPPVERSION="]
