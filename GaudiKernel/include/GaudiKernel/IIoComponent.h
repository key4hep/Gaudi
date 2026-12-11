// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <GaudiKernel/INamedInterface.h>
#include <GaudiKernel/StatusCode.h>

class IIoComponent : virtual public INamedInterface {
public:
  DeclareInterfaceID( IIoComponent, 1, 0 );

  /** @brief callback method to reinitialize the internal state of
   *         the component for I/O purposes (e.g. upon @c fork(2))
   */
  virtual StatusCode io_reinit() = 0;

  virtual StatusCode io_finalize() { return StatusCode::SUCCESS; }
};
