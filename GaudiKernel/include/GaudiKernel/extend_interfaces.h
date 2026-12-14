// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

template <typename... Interfaces>
struct extend_interfaces;

#include <GaudiKernel/IInterface.h>

// -----------------------------------------------------------------------------
// Interface extension classes
// -----------------------------------------------------------------------------
/// Base class to be used to extend an interface.
template <typename... Interfaces>
struct extend_interfaces : virtual public Interfaces... {
  /// take union of the ext_iids of all Interfaces...
  using ext_iids = typename Gaudi::interface_list_cat<typename Interfaces::ext_iids...>::type;

private:
  // hide interfaceID from the interfaces we inherit from to avoid that it leaks in concrete implementations
  static inline const InterfaceID& interfaceID() { return IInterface::interfaceID(); }
};

template <typename I1>
using extend_interfaces1 = extend_interfaces<I1>;
template <typename I1, typename I2>
using extend_interfaces2 = extend_interfaces<I1, I2>;
template <typename I1, typename I2, typename I3>
using extend_interfaces3 = extend_interfaces<I1, I2, I3>;
template <typename I1, typename I2, typename I3, typename I4>
using extend_interfaces4 = extend_interfaces<I1, I2, I3, I4>;
