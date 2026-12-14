# SPDX-FileCopyrightText: 2021 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import pytest

# make sure asserts in GaudiExeTest and SubprocessBaseTest are enhanced by pytest
# (see https://docs.pytest.org/en/stable/how-to/writing_plugins.html#assertion-rewriting)
pytest.register_assert_rewrite("GaudiTesting.GaudiExeTest")
pytest.register_assert_rewrite("GaudiTesting.SubprocessBaseTest")

# allow from GaudiTesting import GaudiExeTest
from .GaudiExeTest import NO_ERROR_MESSAGES, GaudiExeTest  # noqa: F401

# allow from GaudiTesting import platformMatches
from .utils import assert_objects_equal, platform_matches  # noqa: F401
