# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestNamespaceProperties(GaudiExeTest):
    command = ["gaudirun.py", "../../../options/namespace_properties.opts"]
    reference = "../refs/ns_props.yaml"
