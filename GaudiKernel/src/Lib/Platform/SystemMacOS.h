// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
// Dear emacs, this is -*- c++ -*-
#pragma once

#include <string>
#include <vector>

namespace System {
  /// Namespace holding MacOS specific functions
  namespace MacOS {

    /// Get the command line arguments of the process
    std::vector<std::string> cmdLineArgs();

    /// Get the human readable type name from a typeinfo name
    std::string typeinfoName( const char* name );

    /// Get the system's host name
    std::string hostName();

    /// Get the operating system's name
    std::string osName();

    /// Get the operating system's version
    std::string osVersion();

    /// Get the runner machine's type
    std::string machineType();

    /// Get the account name of the current user
    std::string accountName();

  } // namespace MacOS

  /// The platform name to use in the "main" functions
  namespace Platform = MacOS;

} // namespace System
