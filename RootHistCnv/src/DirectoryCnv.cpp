// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
// Include files
#include "DirectoryCnv.h"
//------------------------------------------------------------------------------
//
// Implementation of class :  RootHistCnv::DirectoryCnv
//
// Author :                   Charles Leggett
//
//------------------------------------------------------------------------------
DECLARE_CONVERTER( RootHistCnv::DirectoryCnv )
//------------------------------------------------------------------------------
StatusCode RootHistCnv::DirectoryCnv::createObj( IOpaqueAddress* /* pAddress */, DataObject*& refpObject ) {
  refpObject = new DataObject();
  return StatusCode::SUCCESS;
}

//------------------------------------------------------------------------------
StatusCode RootHistCnv::DirectoryCnv::createRep( DataObject* pObj, IOpaqueAddress*& refpAddr ) {
  if ( changeDirectory( pObj ) ) {
    const char* d_nam = pObj->name().c_str() + 1;
    if ( !gDirectory->GetKey( d_nam ) ) { gDirectory->mkdir( d_nam ); }
    gDirectory->cd( d_nam );
    return createAddress( pObj, gDirectory, nullptr, refpAddr );
  }
  refpAddr = nullptr;
  return StatusCode::FAILURE;
}
