// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/IStateful.h>

class IComponentManager : virtual public IStateful {
public:
  /// InterfaceID
  DeclareInterfaceID( IComponentManager, 1, 0 );

  /// Basic interface id of the managed components.
  virtual const InterfaceID& componentBaseInterface() const = 0;

  /// Function to call to update the outputLevel of the components (after a change in MessageSvc).
  virtual void outputLevelUpdate() = 0;
};
