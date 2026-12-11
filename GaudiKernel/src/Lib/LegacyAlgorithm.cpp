// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/Algorithm.h>

#include <GaudiKernel/ThreadLocalContext.h>

namespace Gaudi {
  namespace details {
    bool LegacyAlgorithmAdapter::isExecuted() const {
      return execState( Gaudi::Hive::currentContext() ).state() == AlgExecState::Done;
    }

    void LegacyAlgorithmAdapter::setExecuted( bool state ) const {
      execState( Gaudi::Hive::currentContext() ).setState( state ? AlgExecState::Done : AlgExecState::None );
    }

    bool LegacyAlgorithmAdapter::filterPassed() const {
      return execState( Gaudi::Hive::currentContext() ).filterPassed();
    }

    void LegacyAlgorithmAdapter::setFilterPassed( bool state ) const {
      execState( Gaudi::Hive::currentContext() ).setFilterPassed( state );
    }
  } // namespace details
} // namespace Gaudi
