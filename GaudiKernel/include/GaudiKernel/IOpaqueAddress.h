// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/ClassID.h>

#include <string>

class IRegistry;

/** @class IOpaqueAddress IOpaqueAddress.h GaudiKernel/IOpaqueAddress.h

    Opaque address interface definition.
    The opaque address defines the behaviour necesary to load
    and store transient objects.

    @author M.Frank
    @version 1.0
*/
class IOpaqueAddress {
public:
  virtual ~IOpaqueAddress() = default;

  /// Add reference to object
  virtual unsigned long addRef() = 0;
  /// release reference to object
  virtual unsigned long release() = 0;
  /// Retrieve class information from link
  virtual const CLID& clID() const = 0;
  /// Retrieve service type
  virtual long svcType() const = 0;
  /// Update branch name
  virtual IRegistry* registry() const = 0;
  /// Update directory pointer
  virtual void setRegistry( IRegistry* r ) = 0;
  /// Retrieve String parameters
  virtual const std::string* par() const = 0;
  /// Access to generic link parameters
  virtual const unsigned long* ipar() const = 0;
};
