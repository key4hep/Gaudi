# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from pathlib import Path

from GaudiTesting import GaudiExeTest


class Test(GaudiExeTest):
    """
    https://its.cern.ch/jira/browse/GAUDI-329
    """

    command = ["gaudirun.py", "-v", "-n"]
    environment = [
        f"PYTHONPATH={Path(__file__).parent.parent.parent/'python'}:$PYTHONPATH"
    ]

    def options(self):
        # Add the fake configurables to the path
        # only the _merge_confDb.py in InstallArea/python/* are used automatically
        import Test_confDb  # noqa: F401

        # ------------------------------------------------------------------------------\
        # https://savannah.cern.ch/bugs/?61144
        from Configurables import MyTestTool

        print(MyTestTool())
        # ------------------------------------------------------------------------------/

    def test_stderr(self, stderr):
        # require empty stderr
        assert not stderr.strip()
