# SPDX-FileCopyrightText: 2026 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class Test(GaudiExeTest):
    """
    A job option that cannot be converted is reported by the algorithm itself,
    with the instance name in the message.
    """

    command = ["gaudirun.py"]
    returncode = 1

    def options(self):
        from Configurables import GaudiTesting__StopLoopAlg as StopLoopAlg

        from Gaudi.Configuration import ApplicationMgr

        ApplicationMgr(
            EvtMax=1,
            EvtSel="NONE",
            HistogramPersistency="NONE",
            TopAlg=[StopLoopAlg("BadOptionAlg", EventCount=99999999999)],
        )

    test_check_line = GaudiExeTest.find_reference_block(
        """
        BadOptionAlg         FATAL Cannot set property 'EventCount' of 'BadOptionAlg' from the job options: Cannot convert '99999999999' for property 'EventCount' in class 'GaudiTesting::StopLoopAlg': std::invalid_argument, cannot parse '99999999999' to int
        EventLoopMgr         ERROR Unable to initialize Algorithm: BadOptionAlg
        """
    )
