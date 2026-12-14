// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/GaudiException.h>
#include <GaudiKernel/IInterface.h>

class INamedInterface;

/** @class IExceptionSvc
 *  The abstract interface for exception handling service
 *  @see GaudiException
 *  @author (1) ATLAS collaboration
 *  @author (2) modified by Vanya BELYAEV ibelyaev@physics.syr.edu
 *  @date 2007-03-08
 */
class IExceptionSvc : virtual public IInterface {
public:
  /// InterfaceID
  DeclareInterfaceID( IExceptionSvc, 3, 0 );
  /// Handle caught GaudiExceptions
  virtual StatusCode handle( const INamedInterface& o, const GaudiException& e ) const = 0;
  /// Handle caught std::exceptions
  virtual StatusCode handle( const INamedInterface& o, const std::exception& e ) const = 0;
  /// Handle caught (unknown)exceptions
  virtual StatusCode handle( const INamedInterface& o ) const = 0;
  /// Handle errors
  virtual StatusCode handleErr( const INamedInterface& o, const StatusCode& s ) const = 0;
};
