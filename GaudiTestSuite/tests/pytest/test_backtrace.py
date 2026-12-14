# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest
from GaudiTesting.preprocessors import RegexpReplacer, normalizeEOL


class TestBacktrace(GaudiExeTest):
    command = ["gaudirun.py", "-v"]
    environment = ["ENABLE_BACKTRACE=1"]
    returncode = 1

    def options(self):
        from Configurables import ApplicationMgr, TestToolAlgFailure, TestToolFailing

        alg = TestToolAlgFailure(
            Tools=[TestToolFailing("Tool")], IgnoreFailure=False, ThrowException=True
        )

        ApplicationMgr(TopAlg=[alg], EvtSel="NONE", EvtMax=1)

    filter_out = normalizeEOL + RegexpReplacer(
        r"#\d+ +0(x[0-9a-fA-F]{4,16})? +.* +\[.*\]",
        r"#N  0xffffffff signature()  [/path/to/libLibrary.so]",
    )
    test_check_line = GaudiExeTest.find_reference_block(
        """
        TestToolAlgFailure   ERROR Exception stack trace
        #N  0xffffffff signature()  [/path/to/libLibrary.so]
        #N  0xffffffff signature()  [/path/to/libLibrary.so]
        #N  0xffffffff signature()  [/path/to/libLibrary.so]
        """,
        preprocessor=filter_out,
    )
