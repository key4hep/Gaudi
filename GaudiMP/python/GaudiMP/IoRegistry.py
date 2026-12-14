# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# @file GaudiMP.IoRegistry
# @purpose hold I/O registration informations
# @author Sebastien Binet <binet@cern.ch>

from GaudiMP.FdsRegistry import FdsDict


class IoRegistry:
    """Singleton class to hold I/O registration and fds information"""

    instances = dict()  # { 'io-comp-name' : {'oldfname':'newfname',...},... }
    fds_dict = FdsDict()
    pass  # IoRegistry
