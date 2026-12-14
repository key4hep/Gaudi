# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
def test():
    import GaudiKernel.Configurable

    allConfigurables = GaudiKernel.Configurable.Configurable.allConfigurables
    allConfigurables.clear()

    from Configurables import MyAlgorithm

    assert not allConfigurables

    alg = MyAlgorithm()
    assert len(allConfigurables) == 1
    assert "MyAlgorithm.PrivToolHandle" not in allConfigurables

    _ = alg.PrivToolHandle
    assert "MyAlgorithm.PrivToolHandle" in allConfigurables
    assert "ToolSvc.PrivToolHandle" not in allConfigurables

    print(list(allConfigurables))
    assert len(allConfigurables) == 2

    allConfigurables.clear()
