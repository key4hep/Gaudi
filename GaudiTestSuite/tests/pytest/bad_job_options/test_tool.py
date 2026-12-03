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
    A job option that cannot be converted is reported by the private tool
    of an algorithm with its full name in the message.
    """

    command = ["gaudirun.py"]
    returncode = 1

    def options(self):
        from Configurables import MyAlgorithm, MyTool

        from Gaudi.Configuration import ApplicationMgr

        alg = MyAlgorithm("MyAlg")
        alg.addTool(MyTool, name="ToolWithName")
        alg.ToolWithName.Int = 99999999999
        ApplicationMgr(
            EvtMax=1,
            EvtSel="NONE",
            HistogramPersistency="NONE",
            TopAlg=[alg],
        )

    test_check_line = GaudiExeTest.find_reference_block(
        """
        MyAlg.ToolWithName   FATAL Cannot set property 'Int' of 'MyAlg.ToolWithName' from the job options: Cannot convert '99999999999' for property 'Int' in class 'MyTool': std::invalid_argument, cannot parse '99999999999' to int
        ToolSvc              ERROR Error setting the properties of tool 'MyAlg.ToolWithName'
        """
    )
