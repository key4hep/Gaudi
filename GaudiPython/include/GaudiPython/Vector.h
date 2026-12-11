// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once
// ============================================================================
// Include files
// ============================================================================
// STD & STL
// ============================================================================
#include <functional>
#include <vector>
// ============================================================================
// GaudiPython
// ============================================================================
#include <GaudiPython/GaudiPython.h>
// ============================================================================

namespace GaudiPython {
  /// useful type definition for  implicit loos
  typedef std::vector<double> Vector;
  typedef Vector              Row;
  typedef std::vector<Row>    Matrix;

  /** @struct _identity
   *  It is here due to 'missing'(?) std::identity
   *  @author Vanya BELYAEV Ivan.Belyaev@lapp.in2p3.fr
   *  @date 2005-08-02
   */
  struct _identity {
    template <typename T>
    T operator()( const T& value ) const {
      return value;
    }
  };

} // end of namespace GaudiPython
