# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import os

from GaudiTesting import GaudiExeTest

OUTPUT_FILE_NAME = "empty-output-file.dst"


def config():
    """
    Configure a job writing to an empty file.
    """
    from Configurables import GaudiPersistency
    from GaudiConfig2 import Configurables as C

    GaudiPersistency()

    out = C.OutputStream(
        ItemList=["/Event#999"],
        Output=f"DATAFILE='PFN:{OUTPUT_FILE_NAME}' SVC='Gaudi::RootCnvSvc' OPT='RECREATE'",
    )
    app = C.ApplicationMgr(EvtMax=0, OutStream=[out.__opt_value__()])

    return [app, out]


class Test(GaudiExeTest):
    """
    Check that an output file is created even if no event is written to it.
    """

    command = ["gaudirun.py", f"{__file__}:config"]

    def test_output_file(self, cwd):
        assert os.path.exists(cwd / OUTPUT_FILE_NAME)
