// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/Algorithm.h>
#include <GaudiKernel/DataObjectHandle.h>
#include <memory>

class IIncidentSvc;
class IncidentListener;
class IIncidentAsyncTestSvc;

class IncidentAsyncTestAlg : public Algorithm {
public:
  using Algorithm::Algorithm;

  StatusCode initialize() override;
  StatusCode execute() override;
  StatusCode finalize() override;

  bool isClonable() const override { return true; }

  static std::string& incident();

private:
  Gaudi::Property<std::string>                               m_serviceName{ this, "ServiceName", "IncTestSvc" };
  Gaudi::Property<std::vector<std::string>>                  m_inpKeys{ this, "inpKeys" };
  Gaudi::Property<std::vector<std::string>>                  m_outKeys{ this, "outKeys" };
  SmartIF<IIncidentAsyncTestSvc>                             m_service;
  std::vector<std::unique_ptr<DataObjectHandle<DataObject>>> m_inputObjHandles;
  std::vector<std::unique_ptr<DataObjectHandle<DataObject>>> m_outputObjHandles;
};
