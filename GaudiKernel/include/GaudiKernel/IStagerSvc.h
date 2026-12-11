// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/IInterface.h>

class IIncidentListener;
class Incident;

class IStagerSvc : virtual public IInterface {
public:
  /// InterfaceID
  DeclareInterfaceID( IStagerSvc, 2, 0 );

  /// Retrieve interface ID
  virtual StatusCode getStreams() = 0;
  virtual StatusCode readAhead()  = 0;
  virtual StatusCode initStage()  = 0;
};
