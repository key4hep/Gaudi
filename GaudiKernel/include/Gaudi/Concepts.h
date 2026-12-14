// SPDX-FileCopyrightText: 2025 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <concepts>

class InterfaceID;

namespace Gaudi {
  template <typename T>
  concept IsInterface = requires {
    { T::interfaceID() } -> std::same_as<const InterfaceID&>;
  };
} // namespace Gaudi
