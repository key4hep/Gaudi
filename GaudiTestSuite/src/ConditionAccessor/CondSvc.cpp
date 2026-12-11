// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0

#include <Gaudi/TestSuite/Conditions/CondSvc.h>

namespace Gaudi::TestSuite::Conditions {

  StatusCode CondSvc::initialize() {

    // Convert alg names vector to a set for easier search
    std::set<std::string> algNameSet( m_algNames.begin(), m_algNames.end() );

    // Get conditions alg pointers
    m_algResourcePool = serviceLocator()->service( "AlgResourcePool" );
    for ( auto& alg : m_algResourcePool->getFlatAlgList() ) {
      if ( algNameSet.contains( alg->name() ) ) { m_condAlgs.insert( alg ); }
    }

    // Get conditions data ids
    for ( auto& name : m_dataNames ) { m_condData.insert( DataObjID( name ) ); }

    return StatusCode::SUCCESS;
  }
} // namespace Gaudi::TestSuite::Conditions
