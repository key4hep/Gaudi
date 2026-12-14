# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from Gaudi.Configuration import ConfigurableUser, importOptions


class MyAlgType(ConfigurableUser):
    __slots__ = {"Cut": 0.0, "Tool1": "None", "Tool2": "None", "File": "None"}

    def getGaudiType(self):
        return "Test"  # To avoid skipping of ConfigurableUser


class MyToolType(ConfigurableUser):
    __slots__ = {"Cut": 0.0}

    def getGaudiType(self):
        return "Test"  # To avoid skipping of ConfigurableUser


tool = MyToolType()
alg = MyAlgType("MyAlg")

alg.Tool2 = tool

importOptions("reference.opts")

alg.Cut = 20.0
