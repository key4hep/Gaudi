# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from conftest import OptParseTest


class Test(OptParseTest):
    """
    https://its.cern.ch/jira/browse/GAUDI-243
    """

    def options(self):
        from Configurables import ApplicationMgr

        from Gaudi.Configuration import ConfigurableUser

        class Brunel(ConfigurableUser):
            __slots__ = {
                "EvtMax": -1,  # Maximum number of events to process
            }

        Brunel().EvtMax = 10
        ApplicationMgr().EvtMax = 20

    expected_dump = {"ApplicationMgr": {"EvtMax": 20}}
