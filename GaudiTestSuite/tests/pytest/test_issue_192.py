# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


def config():
    """
    Dummy no-op configuration function
    """
    return []


class Test(GaudiExeTest):
    """
    Run gaudirun.py with full path to a Python module.

    See https://gitlab.cern.ch/gaudi/Gaudi/-/issues/192
    """

    command = ["gaudirun.py", f"{__file__}:config", "-n"]
