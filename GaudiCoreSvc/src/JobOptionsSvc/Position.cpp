// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include "Position.h"
#include <format>
#include <string>
std::string Gaudi::Parsers::Position::ToString() const {
  return std::format( "{}: ({}, {})", filename_, line_, column_ );
}
