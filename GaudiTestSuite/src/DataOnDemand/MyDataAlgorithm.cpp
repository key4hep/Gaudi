// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
// Include files
#include "MyDataAlgorithm.h"
#include <GaudiKernel/DataObject.h>

// Static Factory declaration

DECLARE_COMPONENT( MyDataAlgorithm )

// Constructor
//------------------------------------------------------------------------------
MyDataAlgorithm::MyDataAlgorithm( const std::string& name, ISvcLocator* ploc ) : Algorithm( name, ploc ) {
  //------------------------------------------------------------------------------
}

//------------------------------------------------------------------------------
StatusCode MyDataAlgorithm::initialize() {
  //------------------------------------------------------------------------------

  info() << "initializing...." << endmsg;
  info() << "....initialization done" << endmsg;

  return StatusCode::SUCCESS;
}

//------------------------------------------------------------------------------
StatusCode MyDataAlgorithm::execute() {
  //------------------------------------------------------------------------------
  info() << "executing...." << endmsg;
  DataObject* tmp = nullptr;
  eventSvc()->retrieveObject( "Rec/Muon/Digits", tmp ).ignore();
  eventSvc()->retrieveObject( "Rec/Muon/Foos", tmp ).ignore();
  info() << "....execution done" << endmsg;
  return StatusCode::SUCCESS;
}

//------------------------------------------------------------------------------
StatusCode MyDataAlgorithm::finalize() {
  //------------------------------------------------------------------------------
  info() << "finalizing...." << endmsg;
  return StatusCode::SUCCESS;
}
