# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestHistogramsWithGlobal(GaudiExeTest):
    command = ["gaudirun.py", "../../../options/Histograms_with_global.py"]
    reference = "../refs/config2/Histograms_wg.yaml"
