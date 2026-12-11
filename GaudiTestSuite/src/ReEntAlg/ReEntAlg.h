// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <Gaudi/Algorithm.h>

/** @class ReEntAlg
 * @brief  an algorithm to test reentrant Algorithms
 * @author Charles Leggett
 */
class ReEntAlg : public Gaudi::Algorithm {

public:
  ReEntAlg( const std::string& name, ISvcLocator* pSvcLocator );
  StatusCode initialize() override;
  StatusCode execute( const EventContext& ctx ) const override;
  StatusCode finalize() override;

private:
  Gaudi::Property<unsigned int> m_sleep{ this, "SleepFor", 1000, "ms to sleep in execute" };

  // Count maximum number of concurrent executions
  mutable std::atomic<int> m_concurrentExecs{ 0 };
  mutable std::atomic<int> m_maxConcurrency{ 0 };
};
