// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/Algorithm.h>
#include <GaudiKernel/IHistorySvc.h>

class History : public Algorithm {
  SmartIF<IHistorySvc> m_histSvc;

public:
  History( const std::string& name, ISvcLocator* pSvcLocator );
  StatusCode initialize() override;
  StatusCode execute() override;
};
