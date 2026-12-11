# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import NO_ERROR_MESSAGES, GaudiExeTest


class Test(GaudiExeTest):
    command = ["Gaudi.exe", "../../options/empty.opts"]

    reference = {"messages_count": NO_ERROR_MESSAGES}
