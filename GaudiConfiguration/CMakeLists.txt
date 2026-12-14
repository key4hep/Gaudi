# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
# GaudiConfiguration subdirectory

# Install python modules
gaudi_install(PYTHON)

gaudi_add_pytest(tests/python
    COVERAGE GaudiConfig2 COVERAGE_OPTIONS --fail-under=99 --show-missing
)

# Note: The file tools/print_limits.cpp is a ROOT macro, so it is not meant to be compiled
