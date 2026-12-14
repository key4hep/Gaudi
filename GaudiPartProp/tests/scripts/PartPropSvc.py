#!/usr/bin/env python
# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# =============================================================================
## @file
#  The configuration file to run QMTest for the package GaudiPartProp
#  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
#  @date   2008-12-02
# =============================================================================
"""
The configuration file to run QMTest for the package GaudiPartProp
"""

__author__ = "Vanya BELYAEV Ivan.Belyaev@nikhef.nl"
__version__ = ""

from GaudiPartProp.PartPropSvc import test

test()
