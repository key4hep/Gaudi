// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <iostream>

class TObject;

/*
 *    Gaudi namespace declaration
 */
namespace Gaudi {

  /**@class HistogramBase HistogramBase.h HistogramSvc/HistogramBase.h
   *
   *   Common base class for all histograms
   *   Use is solely functional to minimize dynamic_casts inside HistogramSvc
   *
   *   @author  M.Frank
   *   @version 1.0
   */
  class HistogramBase {
  public:
    /// ROOT object implementation
    virtual TObject* representation() const = 0;
    /// Adopt ROOT histogram representation
    virtual void adoptRepresentation( TObject* rep ) = 0;
    /// Print histogram to output stream
    virtual std::ostream& print( std::ostream& s ) const = 0;
    /// Write (binary) histogram to output stream
    virtual std::ostream& write( std::ostream& s ) const = 0;
    /// Write (binary) histogram to file
    virtual int write( const char* file_name ) const = 0;
    virtual ~HistogramBase()                         = default;
  }; // class

} // namespace Gaudi
