# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from os.path import dirname, join

__all__ = ("data_root",)

data_root = join(dirname(dirname(dirname(__file__))), "data", "confdb")
