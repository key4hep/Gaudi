#!/usr/bin/env python3
# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# =============================================================================
# =============================================================================
## @file dump_ParticleProperties
#
#  Trivial script to dump the particle properties
#
#  @date   2010-10-22
#  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
#
#  Last modification $Date: 2010-09-10 14:04:49 $
#                 by $Author: ibelyaev $
# =============================================================================
import sys

from GaudiPartProp.DumpParticleProperties import dump

dump([a for a in sys.argv[1:] if "--" != a])
