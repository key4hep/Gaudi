#!/usr/bin/env python3
# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# =============================================================================
"""
*******************************************************************************
*                                                                             *
* Simple example which illustrates the usage of class StringKey               *
*                                                                             *
*******************************************************************************
"""

# =============================================================================
__author__ = "Vanya BELYAEV Ivan.Belyaev@nikhef.nl"
from Configurables import ApplicationMgr
from Configurables import Gaudi__TestSuite__StringKeyEx as SKE

# =============================================================================
# @file
#  Simple example which illustrates the usage of class StringKey
#  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
#  @date 2009-10-07
# =============================================================================

ske = SKE("StringKeys", Key="key", Keys=["a", "b", "key", "c", "d"])

ApplicationMgr(EvtSel="NONE", TopAlg=[ske], EvtMax=10)

# =============================================================================
# The actual job excution
# =============================================================================
if "__main__" == __name__:
    print(__doc__)
    print(__author__)

    from GaudiPython.Bindings import AppMgr

    gaudi = AppMgr()

    gaudi.run(1)

    ske = gaudi.algorithm("StringKeys")

    ske.PropertiesPrint = True

    from GaudiPython.Bindings import gbl as cpp

    SK = cpp.Gaudi.StringKey

    key = SK("new Key")

    print("set new key: ", key)

    ske.Key = key

    keys = [key, "rrr", SK("s")]

    print("set new keys: ", keys)

    ske.Keys = keys

    ske.PropertiesPrint = True

    gaudi.run(1)

# =============================================================================
# The END
# =============================================================================
