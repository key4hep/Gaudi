# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import pytest
from GaudiTesting import GaudiExeTest


@pytest.mark.ctest_fixture_required("gauditestsuite.jira_gaudi_253.prepare")
@pytest.mark.shared_cwd("jira_gaudi_253")
class Test(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../../options/jira_gaudi_253/Read.py"]

    reference = {"messages_count": {"ERROR": 2, "FATAL": 0}}
