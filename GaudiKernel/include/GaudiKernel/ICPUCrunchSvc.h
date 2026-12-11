// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/IService.h>
#include <chrono>

class ICPUCrunchSvc : virtual public IService {

public:
  virtual ~ICPUCrunchSvc() {};

  DeclareInterfaceID( ICPUCrunchSvc, 1, 0 );

public:
  virtual std::chrono::milliseconds crunch_for( const std::chrono::milliseconds& ) const = 0;
};
