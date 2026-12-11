# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from conftest import OptParseTest


# FIXME to be removed once we drop support for qmt files
class Test(OptParseTest):
    command = ["gaudirun.py", "--dry-run", "--verbose", "../pyjobopts/cmdline_conf.qmt"]

    expected_dump = {
        "MessageSvc": {"setDebug": ["AnAlgorithm"], "setFatal": ["AnotherAlg"]}
    }
