# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0

gaudi_add_module(toyexp_det_components
    SOURCES
        src/hit_maker.cpp
    LINK
        Gaudi::Functional
        toyexp_core::toyexp_em
        toyexp_core::toyexp_geom
)
