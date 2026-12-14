// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Include files
#include <GaudiKernel/Algorithm.h>

/** @class MyDataAlgorithm
    Trivial Algorithm for tutotial purposes
        @author nobody
*/

class MyDataAlgorithm : public Algorithm {
public:
  /// Constructor of this form must be provided
  MyDataAlgorithm( const std::string& name, ISvcLocator* pSvcLocator );

  /// Three mandatory member functions of any algorithm
  StatusCode initialize() override;
  StatusCode execute() override;
  StatusCode finalize() override;

private:
};
