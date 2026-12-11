# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestGaudi1044(GaudiExeTest):
    command = ["Gaudi.exe"]
    options = """
            ApplicationMgr.EvtMax = 1L;
            """
