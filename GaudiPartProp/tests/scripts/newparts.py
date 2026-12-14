#!/usr/bin/env python3
# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# =============================================================================
## @file newparts.py
#  Simple test for adding new particle
#  @author Vanya BELYAEV Ivan.Belyaev@itep.ru
#  @date 2018-07-12
# =============================================================================
"""Simple test for adding new particle"""

# =============================================================================
__author__ = "Vanya BELYAEV Ivan.Belyaev@itep.ru"
from pathlib import Path

from Configurables import Gaudi__ParticlePropertySvc

import GaudiPartProp.decorators

# =============================================================================
# The following lines are misunderstood by flake8 - the imports are needed as they
# have necessary side effects
import GaudiPartProp.PartPropAlg  # noqa: F401
import GaudiPartProp.Service  # noqa: F401
from GaudiKernel.SystemOfUnits import GeV, second
from GaudiPython.Bindings import AppMgr

# =============================================================================
## test the nodes
Gaudi__ParticlePropertySvc(
    ParticlePropertiesFile=str(
        Path(__file__).parent / "ParticleTable.dddb-20200424.txt"
    )
)

gaudi = AppMgr()
gaudi.initialize()


## simple test-function
def test():
    """Simple function for the test"""
    pps = gaudi.gaudiPartProp()

    try:
        # If we have no ParticleProperties this isn't going to work
        c = pps.find("chi_c1(1P)")

        ## redefine properties
        line1 = f"{c.name()} 0 {c.pid().pid()} 0.0 {c.mass() / GeV} {c.lifetime() / second:20.12} {c.evtGen()} {c.pythia()} {c.maxWidth() / GeV} "
        line2 = f"{c.name()} 0 {c.pid().pid()} 0.0 {c.mass() / GeV} {-c.width() / GeV:20.12} {c.evtGen()} {c.pythia()} {c.maxWidth() / GeV} "

        pps.Particles = [line1]
        pps.Particles = [line2]
    except ReferenceError:
        pass


# =============================================================================
if "__main__" == __name__:
    test()
