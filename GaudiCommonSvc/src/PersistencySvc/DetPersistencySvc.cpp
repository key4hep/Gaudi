// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0

// Local includes
#include "PersistencySvc.h"

// STL includes
#include <string>

// Implementation specific definitions
#include <GaudiKernel/ISvcLocator.h>

class DetPersistencySvc : virtual public PersistencySvc {
public:
  // Standard Constructor
  DetPersistencySvc( const std::string& name, ISvcLocator* svc );
};

// Instantiation of a static factory class used by clients to create
// instances of this service
DECLARE_COMPONENT( DetPersistencySvc )

// Standard Constructor
DetPersistencySvc::DetPersistencySvc( const std::string& name, ISvcLocator* svc ) : PersistencySvc( name, svc ) {}
