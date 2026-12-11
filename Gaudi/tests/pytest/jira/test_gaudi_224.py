# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from conftest import OptParseTest


class Test(OptParseTest):
    """
    https://its.cern.ch/jira/browse/GAUDI-224
    """

    options = """
    Alg.Prop = { "a" };
    Alg.Prop = @Alg.RefProp;
    Alg.RefProp = { "b" };
    """

    expected_dump = {"Alg": {"Prop": ["b"], "RefProp": ["b"]}}
