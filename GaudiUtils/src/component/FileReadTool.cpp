// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/AlgTool.h>
#include <GaudiKernel/IFileAccess.h>
#include <fstream>

/** @class FileReadTool FileReadTool.h
 *
 *  Basic implementation of the IFileAccess interface.
 *  This tool simply takes a path to a file as url and return the std::istream interface
 *  of std::ifstream.
 *
 *  @author Marco Clemencic
 *  @date 2008-01-18
 */
struct FileReadTool : extends<AlgTool, IFileAccess> {
  /// Standard constructor
  using extends::extends;

  std::unique_ptr<std::istream> open( std::string const& url ) override {
    // remove the optional "file://" from the beginning of the url
    constexpr auto prefix = std::string_view{ "file://" };
    return std::make_unique<std::ifstream>( url.starts_with( prefix ) ? url.substr( prefix.size() ) : url );
  }

  /// Protocols supported by the instance.
  const std::vector<std::string>& protocols() const override {
    /// Vector of supported protocols.
    static const std::vector<std::string> s_protocols = { { "file" } };
    return s_protocols;
  }
};

DECLARE_COMPONENT( FileReadTool )
