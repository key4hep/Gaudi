// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
// Include files
#include "LoopAlg.h"

#include <GaudiKernel/MsgStream.h>

DECLARE_COMPONENT( LoopAlg )

//------------------------------------------------------------------------------
LoopAlg::LoopAlg( const std::string& name, ISvcLocator* pSvcLocator )
    : Algorithm( name, pSvcLocator )
//------------------------------------------------------------------------------
{}

//------------------------------------------------------------------------------
StatusCode LoopAlg::initialize()
//------------------------------------------------------------------------------
{
  auto pService = service<IService>( "ServiceB", true );
  return pService.isValid() ? StatusCode::SUCCESS : StatusCode::FAILURE;
}

//------------------------------------------------------------------------------
StatusCode LoopAlg::execute()
//------------------------------------------------------------------------------
{
  info() << "Execute..." << endmsg;
  return StatusCode::SUCCESS;
}
//------------------------------------------------------------------------------
StatusCode LoopAlg::finalize()
//------------------------------------------------------------------------------
{
  info() << "Finalizing..." << endmsg;
  return StatusCode::SUCCESS;
}
