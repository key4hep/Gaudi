# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from Gaudi.Configuration import INFO, MessageSvc, importOptions

MessageSvc().OutputLevel = INFO

# Hack needed for the test
from GaudiKernel.Configurable import ConfigurableGeneric

myAlg = ConfigurableGeneric("myAlg")
myAlg.Dict = {
    "a": 1,
    "b": 2,
    # "c":3 commented-out
}  # another comment

importOptions("test1.opts")
importOptions("test2.opts")
importOptions("test1.opts")

importOptions("test1.py")
