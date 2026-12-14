// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Include files
#include <GaudiKernel/Algorithm.h>
#include <GaudiKernel/ServiceHandle.h>

class TH1F;
class ITHistSvc;
class TDirectory;

class THistWrite : public Algorithm {

public:
  // Constructor of this form must be provided
  THistWrite( const std::string& name, ISvcLocator* pSvcLocator );

  // Three mandatory member functions of any algorithm
  StatusCode initialize() override;
  StatusCode execute() override;
  StatusCode finalize() override;

private:
  ServiceHandle<ITHistSvc> m_ths{ this, "HistSvc", "THistSvc" };

  void listKeys( TDirectory* td );
};
