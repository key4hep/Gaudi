// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <functional>

class IRegistry;

/** @class IDataStoreAgent IDataStoreAgent.h GaudiKernel/IDataStoreAgent.h

    Generic data agent interface

    @author Markus Frank
*/
class IDataStoreAgent {
public:
  /// destructor
  virtual ~IDataStoreAgent() = default;

  /** Analyse the data object.
  @return Boolean indicating wether the tree below should be analysed
  */
  virtual bool analyse( IRegistry* pObject, int level ) = 0;
};

namespace details {
  template <typename F>
  class GenericDataStoreAgent final : public IDataStoreAgent {
    F f;

  public:
    template <typename G>
    GenericDataStoreAgent( G&& g ) : f{ std::forward<G>( g ) } {}

    bool analyse( IRegistry* pObj, int level ) override { return std::invoke( f, pObj, level ); }
  };
} // namespace details

template <typename F>
::details::GenericDataStoreAgent<F> makeDataStoreAgent( F&& f ) {
  return { std::forward<F>( f ) };
}
