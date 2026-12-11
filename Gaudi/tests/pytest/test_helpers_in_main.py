# SPDX-FileCopyrightText: 2025 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from Gaudi.Main import parseOpt, toOpt


def test_toOpt():
    assert toOpt('some "text"') == '"some \\"text\\""'
    assert toOpt("first\nsecond") == '"first\nsecond"'
    assert toOpt({"a": [1, 2, "3"]}) == '{"a": [1, 2, "3"]}'


def test_parseOpt():
    assert parseOpt("123") == 123
    assert parseOpt('"some\n\\"text\\""') == 'some\n"text"'
    assert parseOpt("") == ""
