# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# deprecated module
import warnings

from GaudiKernel.GaudiHandles import *  # noqa: F401 F403

warnings.warn(
    "GaudiPython: Use 'GaudiKernel.GaudiHandles' module instead of deprecated 'GaudiPython.GaudiHandles'",
    DeprecationWarning,
    stacklevel=3,
)
del warnings
