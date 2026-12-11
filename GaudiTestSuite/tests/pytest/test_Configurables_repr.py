# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
def test_repr():
    import Configurables

    assert repr(Configurables.TestToolAlg("A")) == "TestToolAlg('A')"
    assert repr(Configurables.ToolSvc("B")) == "ToolSvc('B')"
    assert repr(Configurables.TestTool("C")) == "TestTool('ToolSvc.C')"
    assert (
        repr(Configurables.Gaudi__TestSuite__CountSelectedTracks())
        == "Gaudi__TestSuite__CountSelectedTracks('Gaudi::TestSuite::CountSelectedTracks')"
    )
    assert (
        repr(Configurables.Gaudi_Test_MySuperAlg())
        == "Gaudi_Test_MySuperAlg('Gaudi_Test_MySuperAlg')"
    )
