// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/IAlgTool.h>
#include <GaudiKernel/IDataHandleHolder.h>
#include <GaudiKernel/RenounceToolInputsVisitor.h>

void RenounceToolInputsVisitor::operator()( IAlgTool* alg_tool ) {
  IDataHandleHolder* dh_holder = dynamic_cast<IDataHandleHolder*>( alg_tool );
  if ( dh_holder ) {
    for ( const DataObjID& id : m_renounceKeys ) {
      if ( dh_holder->renounceInput( id ) ) { m_logger->renounce( alg_tool->name(), id.key() ); }
    }
  }
}
