# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import pytest
from GaudiTesting import GaudiExeTest


class TestCustomFactory(GaudiExeTest):
    command = ["gaudirun.py"]

    def options(self):
        from Gaudi.Configuration import ApplicationMgr

        ApplicationMgr(
            TopAlg=["PluginServiceTest::CustomFactoryAlgorithm/CFA"],
            EvtSel="NONE",
            EvtMax=1,
        )

    expected = [
        b"created CustomFactoryAlgorithm at",
        b"CFA                   INFO running",
    ]

    @pytest.mark.parametrize("line", expected)
    def test_check_line(self, line, stdout):
        assert line in stdout
