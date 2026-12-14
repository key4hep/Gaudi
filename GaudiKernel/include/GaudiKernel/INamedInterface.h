// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/IInterface.h>
#include <string>

/**
 * @class INamedInterface INamedInterface.h GaudiKernel/INamedInterface.h
 *
 * IInterface compliant class extending IInterface with the name() method.
 *
 * @author Charles Leggett
 */
class INamedInterface : virtual public IInterface {
public:
  /// InterfaceID
  DeclareInterfaceID( INamedInterface, 1, 0 );

  /// Retrieve the name of the instance.
  virtual const std::string& name() const = 0;
};
