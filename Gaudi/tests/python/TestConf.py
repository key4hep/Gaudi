# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
"""
Bunch of fake configurables used for testing.
"""

from GaudiKernel.DataHandle import DataHandle
from GaudiKernel.GaudiHandles import PrivateToolHandle, PublicToolHandle
from GaudiKernel.Proxy.Configurable import Configurable, ConfigurableAlgTool


class APublicTool(ConfigurableAlgTool):
    __slots__ = {}

    def __init__(self, name=Configurable.DefaultName, **kwargs):
        super().__init__(name)
        for n, v in kwargs.items():
            setattr(self, n, v)

    def getDlls(self):
        return "None"

    def getType(self):
        return "APublicTool"


class APrivateTool(ConfigurableAlgTool):
    __slots__ = {}

    def __init__(self, name=Configurable.DefaultName, **kwargs):
        super().__init__(name)
        for n, v in kwargs.items():
            setattr(self, n, v)

    def getDlls(self):
        return "None"

    def getType(self):
        return "APrivateTool"


class MyTestTool(ConfigurableAlgTool):
    __slots__ = {
        "PubToolHndl": PublicToolHandle("APublicTool"),
        "PrivToolHndl": PrivateToolHandle("APrivateTool"),
        "PrivEmptyToolHndl": PrivateToolHandle(""),
        "Text": "some text",
        "Int": 23,
        "DataHandle": DataHandle("Location", "R"),
    }

    def __init__(self, name=Configurable.DefaultName, **kwargs):
        super().__init__(name)
        for n, v in kwargs.items():
            setattr(self, n, v)

    def getDlls(self):
        return "None"

    def getType(self):
        return "MyTestTool"
