# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0

# A header-only library: the geometry is a plain description of the detector.
gaudi_add_header_only_library(toyexp_geom
    LINK Gaudi::GaudiKernel
)
