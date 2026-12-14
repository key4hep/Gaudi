// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/ContainedObject.h>

ContainedObject::~ContainedObject() {
  // If the object is contained in a container, remove it from there
  if ( m_parent ) m_parent->remove( this );
}
