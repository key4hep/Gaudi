# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import ExtPropValidator
from GaudiTesting import GaudiExeTest


class TestExtendedOpts(GaudiExeTest):
    command = ["Gaudi.exe", "../../../options/ExtendedProperties.opts"]

    def test_validate_output(self, stdout):
        ExtPropValidator.validate(stdout.decode())
