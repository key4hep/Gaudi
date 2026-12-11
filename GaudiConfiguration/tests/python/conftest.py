# SPDX-FileCopyrightText: 2023 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import pytest
from GaudiConfig2 import Configurable, useGlobalInstances


@pytest.fixture
def with_global_instances():
    Configurable.instances.clear()
    useGlobalInstances(True)
    yield
    Configurable.instances.clear()
    useGlobalInstances(False)
