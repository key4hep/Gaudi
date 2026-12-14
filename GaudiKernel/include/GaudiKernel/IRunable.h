// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/IInterface.h>

/** @class IRunable IRunable.h GaudiKernel/IRunable.h

    Runable interface definition. Package GaudiKernel

    Abstract interface of an object to be "run".
    Best analogy: java.thread.Thread.run().
    A known user is the application manager, which
    gives control to a runable for execution of the event loop.

   @author Markus Frank
   @version 2.0
*/
class IRunable : virtual public IInterface {
public:
  /// InterfaceID
  DeclareInterfaceID( IRunable, 2, 0 );

  /// Run the class implementation
  virtual StatusCode run() = 0;
};
