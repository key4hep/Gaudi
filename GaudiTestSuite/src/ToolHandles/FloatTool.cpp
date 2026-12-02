/***********************************************************************************\
* (c) Copyright 1998-2026 CERN for the benefit of the LHCb and ATLAS collaborations *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
#include "FloatTool.h"
#include <GaudiKernel/ThreadLocalContext.h>

float Gaudi::TestSuite::FloatTool::getFloat() const {
  return *m_float.get( Gaudi::Hive::currentContext() );
} // Not ideal but necessary for now

DECLARE_COMPONENT( Gaudi::TestSuite::FloatTool )
