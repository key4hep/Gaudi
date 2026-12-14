// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once
/// Forward declarations for Gaudi/Property.h

/// macro to help implementing backward compatible changed
/// in derived projects
#define GAUDI_PROPERTY_v2

namespace Gaudi {
  namespace Details {
    class PropertyBase;
    namespace Property {
      struct NullVerifier;
      struct UpdateHandler;
    } // namespace Property
  } // namespace Details
  template <class TYPE, class VERIFIER, class HANDLERS>
  class Property;
} // namespace Gaudi
