// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/Service.h>

struct ServiceB : Service {
  using Service::Service;
  StatusCode initialize() override;
};
