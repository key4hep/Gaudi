# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
print("ciao")
from GaudiConfig2.Configurables.TestConf import MyAlg


def confFunction():
    return [MyAlg(AnIntProp=123)]
