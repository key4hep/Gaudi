# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import pytest
from GaudiTesting.GaudiExeTest import GaudiExeTest


class TestAlgorithmDestructor(GaudiExeTest):
    command = ["gaudirun.py", "-v"]

    def options(self):
        from Configurables import ApplicationMgr
        from Configurables import Gaudi__Sequencer as Sequencer
        from Configurables import GaudiTesting__DestructorCheckAlg as dca

        ApplicationMgr(
            TopAlg=[
                dca("TopAlg"),
                Sequencer("seq1", Members=[dca("SequencerAlg"), dca("SharedAlg")]),
                Sequencer(
                    "seq2",
                    Members=[
                        dca("SharedAlg"),
                        dca("SharedAlg2"),
                    ],
                ),
                Sequencer("seq3", Members=[dca("SharedAlg2")]),
            ],
            EvtSel="NONE",
            EvtMax=2,
        )

    blocks = [
        "Destructor of TopAlg",
        "Destructor of SequencerAlg",
        "Destructor of SharedAlg",
        "Destructor of SharedAlg2",
    ]

    @pytest.mark.parametrize("block", blocks)
    def test_check_line(self, block):
        GaudiExeTest.find_reference_block(block)
