# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from conftest import OptParseTest


class TestGaudi218(OptParseTest):
    """
    https://its.cern.ch/jira/browse/GAUDI-218
    """

    options = """
    MyAlg.MyOpt = "a"; // Test "comment"
    OtherAlg.MyOpt = 1;
    // grep "// STRIP SELECTION" | awk ...
    AnotherAlg.Opt = 1;
    """

    expected_dump = {
        "MyAlg": {"MyOpt": "a"},
        "OtherAlg": {"MyOpt": 1},
        "AnotherAlg": {"Opt": 1},
    }
