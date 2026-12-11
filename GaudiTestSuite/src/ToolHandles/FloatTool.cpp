// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include "FloatTool.h"
#include <GaudiKernel/ThreadLocalContext.h>

float Gaudi::TestSuite::FloatTool::getFloat() const {
  return *m_float.get( Gaudi::Hive::currentContext() );
} // Not ideal but necessary for now

DECLARE_COMPONENT( Gaudi::TestSuite::FloatTool )
