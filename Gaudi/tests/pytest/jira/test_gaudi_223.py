# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from conftest import OptParseTest


class Test(OptParseTest):
    """
    https://its.cern.ch/jira/browse/GAUDI-223
    """

    environment = [
        "VAR1=v1",
        "VAR2=v2",
    ]

    options = """
    Alg.Prop1 = "$VAR1";
    Alg.Prop2 = { "$VAR1", "$VAR2" };
    Alg.Prop3 = ( "$VAR1", "$VAR2" );
    Alg.Prop4 = { "$VAR1": "value", "key": "$VAR2" };
    """

    expected_dump = {
        "Alg": {
            "Prop1": "$VAR1",
            "Prop2": ["$VAR1", "$VAR2"],
            "Prop3": ("$VAR1", "$VAR2"),
            "Prop4": {"$VAR1": "value", "key": "$VAR2"},
        }
    }
