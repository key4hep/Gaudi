// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

// STD
#include <string>

namespace RootHistCnv {

  /** @class RootCompressionSettings RootCompressionSettings.h
   *
   *  Simple class to decode a ROOT compression settings string,
   *  of the form '<Alg>:<level>' into the integer code to pass
   *  to ROOT.
   *
   *  @author Chris Jones
   *  @date   2013-10-24
   */

  class RootCompressionSettings {
    /// The cached ROOT compression level int
    int m_level;

  public:
    /// Standard constructor
    RootCompressionSettings( const std::string& settings );

    /// Get the level
    int level() const { return m_level; }
  };
} // namespace RootHistCnv
