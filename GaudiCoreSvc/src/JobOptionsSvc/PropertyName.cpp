// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include "PropertyName.h"

std::string Gaudi::Parsers::PropertyName::FullName() const { return ( HasClient() ? client_ + "." : "" ) + property_; }
std::string Gaudi::Parsers::PropertyName::ToString() const { return FullName(); }
