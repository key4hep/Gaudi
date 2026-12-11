// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "IIncidentAsyncTestSvc.h"
#include <Gaudi/Property.h>
#include <GaudiKernel/EventContextHash.h>
#include <GaudiKernel/IIncidentListener.h>
#include <GaudiKernel/Service.h>
#include <GaudiKernel/SmartIF.h>
#include <mutex>
#include <tbb/concurrent_unordered_map.h>
class ISvcLocator;
class IMessageSvc;
class IIncidentSvc;

/** @class IncidentRegistryTestListener IncidentListenerTest.h
 *
 */
class IncidentAsyncTestSvc final : public extends<Service, IIncidentListener, IIncidentAsyncTestSvc> {

public:
  /// Constructor
  using extends::extends;

  StatusCode initialize() override;
  StatusCode finalize() override;

  /// Reimplements from IIncidentListener
  void handle( const Incident& incident ) override;
  void getData( uint64_t* data, EventContext* ctx = 0 ) const override;

private:
  Gaudi::Property<uint64_t>                 m_fileOffset{ this, "FileOffset", 100000000 };
  Gaudi::Property<uint64_t>                 m_eventMultiplier{ this, "EventMultiplier", 1000 };
  Gaudi::Property<std::vector<std::string>> m_incidentNames{ this, "IncidentNames" };
  Gaudi::Property<long>                     m_prio{ this, "Priority", 0 };
  SmartIF<IMessageSvc>                      m_msgSvc;
  SmartIF<IIncidentSvc>                     m_incSvc;
  tbb::concurrent_unordered_map<EventContext, uint64_t, EventContextHash, EventContextHash> m_ctxData;
  std::mutex                                                                                m_eraseMutex;
};
