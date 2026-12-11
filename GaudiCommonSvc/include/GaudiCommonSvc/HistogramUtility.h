// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/HistogramBase.h>

namespace Gaudi {
  template <class Q, class T>
  T* getRepresentation( const Q& hist ) {
    auto p = dynamic_cast<const HistogramBase*>( &hist );
    return p ? dynamic_cast<T*>( p->representation() ) : nullptr;
  }
} // namespace Gaudi
