// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include "DataCreator.h"
#include <GaudiKernel/DataObject.h>

// Static Factory declaration
DECLARE_COMPONENT( DataCreator )

//------------------------------------------------------------------------------
StatusCode DataCreator::initialize() {
  //------------------------------------------------------------------------------
  info() << "initializing...." << endmsg;
  return StatusCode::SUCCESS;
}

//------------------------------------------------------------------------------
StatusCode DataCreator::execute() {
  //------------------------------------------------------------------------------
  info() << "executing...." << endmsg;
  return eventSvc()->registerObject( m_data, new DataObject() );
}

//------------------------------------------------------------------------------
StatusCode DataCreator::finalize() {
  //------------------------------------------------------------------------------
  info() << "finalizing...." << endmsg;
  return StatusCode::SUCCESS;
}
