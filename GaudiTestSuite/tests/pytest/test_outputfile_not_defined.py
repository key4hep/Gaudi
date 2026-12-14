# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


def config():
    """
    Configure a job writing to an empty file.
    """
    from Configurables import GaudiPersistency
    from GaudiConfig2 import Configurables as C

    GaudiPersistency()

    out = C.OutputStream(
        ItemList=["/Event#999"],
    )
    app = C.ApplicationMgr(EvtMax=1, OutStream=[out.__opt_value__()])

    return [app, out]


class Test(GaudiExeTest):
    """
    Check that an output file is created even if no event is written to it.
    """

    command = ["gaudirun.py", f"{__file__}:config"]
    returncode = 1

    def test_stdout(self, stdout):
        assert b"OutputStream instances require an output" in stdout
