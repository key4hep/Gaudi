# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
"""
Hand-written confDb file for tests.
"""


def _fillCfgDb():
    from GaudiKernel.Proxy.ConfigurableDb import CfgDb

    # get a handle on the repository of Configurables
    cfgDb = CfgDb()
    cfgDb.add(
        configurable="MyTestTool", package="GaudiTests", module="TestConf", lib="None"
    )
    cfgDb.add(
        configurable="APublicTool", package="GaudiTests", module="TestConf", lib="None"
    )
    cfgDb.add(
        configurable="APrivateTool", package="GaudiTests", module="TestConf", lib="None"
    )

    return  # _fillCfgDb


# fill cfgDb at module import...
try:
    _fillCfgDb()
    # house cleaning...
    del _fillCfgDb
except Exception as err:
    print(f"Py:ConfigurableDb   ERROR Problem with [{__name__}] content!")
    print("Py:ConfigurableDb   ERROR", err)
    print("Py:ConfigurableDb   ERROR   ==> culprit is package [Test] !")
