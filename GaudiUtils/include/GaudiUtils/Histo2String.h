// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once
// ============================================================================
// Include files
// ============================================================================
// STD & STL
// ============================================================================
#include <iosfwd>
#include <string>
// ============================================================================
// GaudiKernel
// ============================================================================
#include <GaudiKernel/StatusCode.h>
// ============================================================================
// forward declarations
// ============================================================================
// Forward declarations
// ============================================================================
// AIDA
// ============================================================================
namespace AIDA {
  class IHistogram1D;
  class IHistogram2D;
  class IHistogram3D;
} // namespace AIDA
// ============================================================================
// ROOT
// ============================================================================
class TH1D; // ROOT
class TH2D; // ROOT
class TH3D; // ROOT
class TH1F; // ROOT
class TH2F; // ROOT
class TH3F; // ROOT
// ============================================================================
namespace Gaudi {
  // ===========================================================================
  namespace Utils {
    // =========================================================================
    /** stream the ROOT histogram into output stream
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param stream (OUTPUT) the stream
     *  @param asXML  (INPUT)  use XML-format
     *  @return the updated stream
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::ostream& toStream( const TH1D& histo, std::ostream& stream, const bool asXML = false );
    // =========================================================================
    /** stream the ROOT histogram into output stream
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param stream (OUTPUT) the stream
     *  @param asXML  (INPUT)  use XML-format
     *  @return the updated stream
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::ostream& toStream( const TH2D& histo, std::ostream& stream, const bool asXML = false );
    // =========================================================================
    /** stream the ROOT histogram into output stream
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param stream (OUTPUT) the stream
     *  @param asXML  (INPUT)  use XML-format
     *  @return the updated stream
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::ostream& toStream( const TH3D& histo, std::ostream& stream, const bool asXML = false );
    // =========================================================================
    /** stream the ROOT histogram into output stream
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param stream (OUTPUT) the stream
     *  @param asXML  (INPUT)  use XML-format
     *  @return the updated stream
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::ostream& toStream( const TH1F& histo, std::ostream& stream, const bool asXML = false );
    // =========================================================================
    /** stream the ROOT histogram into output stream
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param stream (OUTPUT) the stream
     *  @param asXML  (INPUT)  use XML-format
     *  @return the updated stream
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::ostream& toStream( const TH2F& histo, std::ostream& stream, const bool asXML = false );
    // ========================================================================
    /** stream the AIDA histogram into output stream
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param stream (OUTPUT) the stream
     *  @param asXML  (INPUT)  use XML-format
     *  @return the updated stream
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::ostream& toStream( const TH3F& histo, std::ostream& stream, const bool asXML = false );
    // ========================================================================
    /** stream the AIDA histogram into output stream
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param stream (OUTPUT) the stream
     *  @param asXML  (INPUT)  use XML-format
     *  @return the updated stream
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::ostream& toStream( const AIDA::IHistogram1D& histo, std::ostream& stream, const bool asXML = false );
    // ========================================================================
    /** stream the AIDA histogram into output stream
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param stream (OUTPUT) the stream
     *  @param asXML  (INPUT)  use XML-format
     *  @return the updated stream
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::ostream& toStream( const AIDA::IHistogram2D& histo, std::ostream& stream, const bool asXML = false );
    // ========================================================================
    /** stream the AIDA histogram into output stream
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param stream (OUTPUT) the stream
     *  @param asXML  (INPUT)  use XML-format
     *  @return the updated stream
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::ostream& toStream( const AIDA::IHistogram3D& histo, std::ostream& stream, const bool asXML = false );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( const TH1D& histo, const bool asXML = false );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( const TH2D& histo, const bool asXML = false );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( const TH3D& histo, const bool asXML = false );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( const TH1F& histo, const bool asXML = false );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( const TH2F& histo, const bool asXML = false );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( const TH3F& histo, const bool asXML = false );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( const AIDA::IHistogram1D& histo, const bool asXML = false );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( const AIDA::IHistogram2D& histo, const bool asXML = false );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( const AIDA::IHistogram3D& histo, const bool asXML = false );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( const AIDA::IHistogram1D* histo );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( AIDA::IHistogram1D* histo );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( const TH1D* histo );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( TH1D* histo );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( const TH2D* histo );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( TH2D* histo );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( const TH3D* histo );
    // ========================================================================
    /** convert the histogram into the string
     *  @param histo  (INPUT)  the histogram to be streamed
     *  @param asXML  (INPUT)  use XML-format
     *  @return the string representation of the histogram
     *  @author Vanya BELYAEV Ivan.Belyaev@nikhef.nl
     *  @date 2009-09-26
     */
    std::string toString( TH3D* histo );
    // ========================================================================
  } // namespace Utils
  // ==========================================================================
} //                                                     end of namespace Gaudi
// ============================================================================
// The END
// ============================================================================
