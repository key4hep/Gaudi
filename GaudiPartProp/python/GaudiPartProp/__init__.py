#!/usr/bin/env python3
# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# =============================================================================
## @file GaudiPartProp/__init__.py
#  Helper file/module for GaudiPartProp package
#  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
#  date 2008-12-01
# =============================================================================
"""
Helper file/module for GaudiPartProp package
"""

# =============================================================================
__author__ = "Vanya BELYAEV Ivan.Belyaev@nikhef.nl"
__version__ = ""
# =============================================================================
# The following is misunderstood by flake8 - the import is needed as it
# defines this for module scripts
from ._default_table import DEFAULT_PARTICLE_PROPERTY_FILE  # noqa: F401
