// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/Algorithm.h>

#include <memory>

class IIncidentSvc;
class IncidentListenerTest;

class IncidentListenerTestAlg : public Algorithm {
public:
  using Algorithm::Algorithm;

  StatusCode initialize() override;
  StatusCode execute() override;
  StatusCode finalize() override;

  static std::string& incident();

private:
  static std::string                                   s_incidentType;
  SmartIF<IIncidentSvc>                                m_incSvc;
  std::array<std::unique_ptr<IncidentListenerTest>, 6> m_listener;
};
