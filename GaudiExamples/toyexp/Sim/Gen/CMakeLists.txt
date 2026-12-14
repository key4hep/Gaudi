# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0

gaudi_add_module(toyexp_gen_components
    SOURCES
        src/init.cpp
        src/elastic.cpp
    LINK
        Gaudi::Functional
        toyexp_core::toyexp_em
        fmt::fmt
)
