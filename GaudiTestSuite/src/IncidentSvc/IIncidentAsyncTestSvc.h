// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/IInterface.h>
#include <mutex>

class EventContext;
/** @class IncidentRegistryTestListener IncidentListenerTest.h
 *
 */
class IIncidentAsyncTestSvc : virtual public IInterface {

public:
  DeclareInterfaceID( IIncidentAsyncTestSvc, 1, 0 );
  virtual void getData( uint64_t* data, EventContext* ctx = 0 ) const = 0;
};
