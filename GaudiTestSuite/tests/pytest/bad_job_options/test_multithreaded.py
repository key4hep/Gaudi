#####################################################################################
# (c) Copyright 2026 CERN for the benefit of the LHCb and ATLAS collaborations      #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                            #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################
from GaudiTesting import GaudiExeTest


class Test(GaudiExeTest):
    """
    A job option that cannot be converted is reported by the algorithm itself
    when it is initialized by the multithreaded scheduler.
    """

    command = ["gaudirun.py"]
    returncode = 1

    def options(self):
        from Configurables import (
            AlgResourcePool,
            ApplicationMgr,
            HiveSlimEventLoopMgr,
            HiveWhiteBoard,
        )
        from Configurables import GaudiTesting__StopLoopAlg as StopLoopAlg

        slimeventloopmgr = HiveSlimEventLoopMgr(SchedulerName="AvalancheSchedulerSvc")
        ApplicationMgr(
            TopAlg=[StopLoopAlg("BadOptionAlg", EventCount=99999999999)],
            EvtSel="NONE",
            EvtMax=1,
            EventLoop=slimeventloopmgr,
            ExtSvc=[AlgResourcePool(), HiveWhiteBoard("EventDataSvc")],
        )

    test_check_line = GaudiExeTest.find_reference_block(
        """
        BadOptionAlg         FATAL Cannot set property 'EventCount' of 'BadOptionAlg' from the job options: Cannot convert '99999999999' for property 'EventCount' in class 'GaudiTesting::StopLoopAlg': std::invalid_argument, cannot parse '99999999999' to int
        AlgorithmManager     ERROR Failed to initialize algorithm: [BadOptionAlg]
        AlgResourcePool      ERROR Unable to create or initialize Algorithm: GaudiTesting::StopLoopAlg/BadOptionAlg
        """
    )
