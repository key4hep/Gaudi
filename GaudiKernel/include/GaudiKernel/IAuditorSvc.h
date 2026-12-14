// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <Gaudi/IAuditor.h>
#include <GaudiKernel/IService.h>
#include <GaudiKernel/System.h>

#include <optional>
#include <string>

/**
 * The interface implemented by the IAuditorSvc base class.
 * @author Pere Mato
 */
class IAuditorSvc : virtual public extend_interfaces<IService, Gaudi::IAuditor> {
public:
  /// InterfaceID
  DeclareInterfaceID( IAuditorSvc, 4, 0 );

  /// management functionality: retrieve an Auditor
  virtual Gaudi::IAuditor* getAuditor( std::string const& name ) const = 0;
  /// management functionality: check if an Auditor exists
  virtual bool hasAuditor( std::string const& name ) const = 0;

  /// adds a new Auditor
  virtual StatusCode addAuditor( std::string const& name ) = 0;

  /// removes an Auditor. Returns whether the removal was successful if the Auditor was present
  virtual std::optional<StatusCode> removesAuditor( std::string const& name ) = 0;
};
