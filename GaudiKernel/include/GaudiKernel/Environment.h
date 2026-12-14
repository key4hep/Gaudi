// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/StatusCode.h>
#include <GaudiKernel/SystemBase.h>
#include <string>

/** Note: OS specific details for environment resolution

    Entrypoints:

    @author:  M.Frank
    @version: 1.0
*/
namespace System {
  std::string homeDirectory();
  std::string tempDirectory();
  StatusCode  resolveEnv( const std::string& var, std::string& res, int recusions = 124 );
} // namespace System
