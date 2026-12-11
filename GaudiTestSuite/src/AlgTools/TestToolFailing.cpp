// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
/*
 * TestToolFailing.cpp
 *
 *  @author: Marco Clemencic
 *  @date: 2008-10-22
 */

// from Gaudi
#include <GaudiKernel/AlgTool.h>

#include "ITestTool.h"

class TestToolFailing : public extends<AlgTool, ITestTool> {

public:
  using extends::extends;

  /// Initialize method
  StatusCode initialize() override;
};

// Declaration of the Tool Factory
DECLARE_COMPONENT( TestToolFailing )

StatusCode TestToolFailing::initialize() {
  debug() << "Initialize" << endmsg;
  if ( !base_class::initialize() ) return StatusCode::FAILURE;

  error() << "Initialization failure" << endmsg;
  return StatusCode::FAILURE;
}
