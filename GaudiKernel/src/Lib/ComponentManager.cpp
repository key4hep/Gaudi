// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
/*
 * ComponentManager.cpp
 *
 *  Created on: Feb 20, 2009
 *      Author: Marco Clemencic
 */

#include <GaudiKernel/ComponentManager.h>

//------------------------------------------------------------------------------
// Constructor
ComponentManager::ComponentManager( IInterface* application, const InterfaceID& baseIID )
    : m_application( application ), m_stateful( application ), m_basicInterfaceId( baseIID ) {}

//------------------------------------------------------------------------------
// Basic interface id of the managed components.
const InterfaceID& ComponentManager::componentBaseInterface() const { return m_basicInterfaceId; }

void const* ComponentManager::i_cast( const InterfaceID& iid ) const {
  // try local interfaces
  if ( auto output = base_class::i_cast( iid ); output ) { return output; }
  // fall back on the owner, if local interface didn't match...
  return m_application->i_cast( iid );
}
