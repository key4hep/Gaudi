// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <Gaudi/Parsers/CommonParsers.h>
#include <Math/SVector.h>
#include <algorithm>
#include <vector>

/** @file
 *  Declaration of parsing functions for generic vectors to allow
 *  their usage as properties for Gaudi components
 *
 *  @attention! this file must be included *BEFORE* *
 *   any direct or indirect inclusion of GaudiKernel/ToStream.h
 *
 *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
 *  @date 2009-09-05
 */
namespace Gaudi {
  namespace Parsers {
    /** parse SVector
     *  @param result (output) the parsed vector
     *  @param input  (input)  the input string
     *  @return status code
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-05
     */
    template <class SCALAR, unsigned int N>
    StatusCode parse( ROOT::Math::SVector<SCALAR, N>& result, std::string_view input ) {
      std::vector<double> tmp;
      StatusCode          sc = parse( tmp, input );
      if ( sc.isFailure() ) { return sc; }
      if ( N != tmp.size() ) { return StatusCode::FAILURE; }
      std::copy( tmp.begin(), tmp.end(), result.begin() );
      return StatusCode::SUCCESS;
    }
  } // namespace Parsers

  namespace Utils {
    template <class SCALAR>
    std::ostream& toStream( const SCALAR&, std::ostream& );
    /** the general streaming function for SVector using python-tupel format
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-10-07
     */
    template <class SCALAR, unsigned int N>
    std::ostream& toStream( const ROOT::Math::SVector<SCALAR, N>& obj, std::ostream& s ) {
      s << "( ";
      for ( auto cur = obj.begin(); obj.end() != cur; ++cur ) {
        if ( obj.begin() != cur ) { s << " , "; }
        toStream( *cur, s );
      }
      return s << " )";
    }
  } // namespace Utils
} // namespace Gaudi
