// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/Algorithm.h>
#include <GaudiKernel/DataStoreItem.h>
#include <GaudiKernel/ThreadLocalContext.h>

class HiveReadAlgorithm : public Algorithm {
public:
  using Algorithm::Algorithm;
  StatusCode initialize() override;
  StatusCode execute() override;
};

DECLARE_COMPONENT( HiveReadAlgorithm )

StatusCode HiveReadAlgorithm::initialize() {
  StatusCode sc = Algorithm::initialize();
  if ( !sc ) return sc;
  return evtSvc()->addPreLoadItem( DataStoreItem( "/Event", 99 ) );
}

StatusCode HiveReadAlgorithm::execute() {
  info() << "Running now for event " << Gaudi::Hive::currentContext().evt() << endmsg;
  return evtSvc()->preLoad();
}
