#!/usr/bin/env python3
# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# =============================================================================
# =============================================================================
## @file DumpParticleProperties.py
#  Demo-file for interactive work with new Particle Property Service
#  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
#  @date 2010-10-22
# =============================================================================
"""Trivial script to dump the table of Particle Properties"""

# =============================================================================
__author__ = "Vanya BELYAEV Ivan.Belyaev@nikhef.nl"
# =============================================================================


def dump():
    from Configurables import MessageSvc

    import GaudiPartProp.PartPropAlg

    # The following is misunderstood by flake8 - the import is needed as it
    # has necessary side effects
    import GaudiPartProp.Service  # noqa: F401

    MessageSvc(OutputLevel=6)

    from GaudiPython.Bindings import AppMgr

    gaudi = AppMgr()

    gaudi.initialize()

    pps = gaudi.gaudiPartProp()

    print(pps.all())


# =============================================================================
if "__main__" == __name__:
    dump()
