# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest
from GaudiTesting.preprocessors import LineSkipper, normalizeTestSuite


class TestNamespaceProperties(GaudiExeTest):
    command = ["Gaudi.exe", "../../../options/namespace_properties.opts"]
    reference = "../refs/ns_props.yaml"

    # hide a difference between JobOptionsSvc and Configurables
    preprocessor = normalizeTestSuite + LineSkipper(
        strings=["INFO Job options successfully"]
    )
