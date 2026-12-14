// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/IInterface.h>
#include <GaudiKernel/Incident.h>
#include <string>

class EventContext;

/** @class IIncidentListener IIncidentListener.h GaudiKernel/IIncidentListener.h
    The interface implemented by any class wanting to listen to Incidents.
    @author Pere Mato
*/
class IIncidentListener : virtual public IInterface {
public:
  /// InterfaceID
  DeclareInterfaceID( IIncidentListener, 2, 0 );

  /// Inform that a new incident has occurred
  virtual void handle( const Incident& ) = 0;
};
