# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from conftest import OptParseTest


class Test(OptParseTest):
    """
    https://its.cern.ch/jira/browse/GAUDI-241
    """

    def options(self):
        from Configurables import DataStreamTool as MyTool

        from Gaudi.Configuration import INFO

        pub = MyTool("Public")
        pub.addTool(MyTool, "Private")
        pub.Private.OutputLevel = INFO

    expected_dump = {"ToolSvc.Public.Private": {"OutputLevel": 3}}
