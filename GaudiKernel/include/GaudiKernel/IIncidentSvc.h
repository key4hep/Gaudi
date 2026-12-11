// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/EventContextHash.h>
#include <GaudiKernel/IInterface.h>
#include <GaudiKernel/Incident.h>
#include <memory>
#include <string>
#include <vector>

class IIncidentListener;

/** @class IIncidentSvc IIncidentSvc.h GaudiKernel/IIncidentSvc.h

    The interface implemented by the IncidentSvc service. It is used by
    Listeners to declare themselves that they are interested by Incidents
    of a certain type and by Incident originators.

    @author Pere Mato
*/
class IIncidentSvc : virtual public IInterface {
public:
  /// InterfaceID
  DeclareInterfaceID( IIncidentSvc, 2, 0 );

  /** Add listener
      @param lis Listener address
      @param type Incident type
      @param priority  Priority in handling incident
  */
  virtual void addListener( IIncidentListener* lis, const std::string& type = "", long priority = 0,
                            bool rethrow = false, bool singleShot = false ) = 0;
  /** Remove listener
      @param lis Listener address
      @param type Incident type
  */
  virtual void removeListener( IIncidentListener* lis, const std::string& type = "" ) = 0;

  //@TODO: return vector by value instead...
  virtual void getListeners( std::vector<IIncidentListener*>& lis, const std::string& type = "" ) const = 0;

  /** Fire an Incident
      @param Incident being fired
  */
  virtual void fireIncident( const Incident& incident ) = 0;

  /** Listener properties */
  struct Listener final {
    IIncidentListener* iListener{ nullptr };
    long               priority{ 0 };
    bool               rethrow{ false };
    bool               singleShot{ false };
  };

  /** List of incidents and their listeners */
  typedef std::vector<std::pair<std::unique_ptr<Incident>, std::vector<Listener>>> IncidentPack;

  /** Get List of asynchronous incidents and their listeners */
  virtual IIncidentSvc::IncidentPack getIncidents( const EventContext* ctx ) = 0;

  /** Fire an Incident, Incident ownership has to be passed to the
      service since it is going to be accessed asynchronously
      @param Incident being fired
  */
  virtual void fireIncident( std::unique_ptr<Incident> incident ) = 0;
};
