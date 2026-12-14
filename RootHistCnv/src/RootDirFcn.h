// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <string>

namespace RootHistCnv {

  bool RootCd( const std::string& full );

  bool RootMkdir( const std::string& full );

  std::string RootPwd();

  bool RootTrimLeadingDir( std::string& full, std::string dir );
} // namespace RootHistCnv
