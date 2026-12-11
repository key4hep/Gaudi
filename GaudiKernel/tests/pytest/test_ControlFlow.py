# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from test_Configurables import MyAlg

from GaudiKernel.Configurable import Configurable


def test_unique_getFullName():
    Configurable.allConfigurables.clear()

    s = MyAlg("a") & MyAlg("b")
    assert s.getFullName() == s.getFullName()

    s = MyAlg("a") >> MyAlg("b")
    assert s.getFullName() == s.getFullName()
