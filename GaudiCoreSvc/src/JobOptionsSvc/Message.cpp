// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include "Messages.h"

#include <format>

namespace gp = Gaudi::Parsers;

void gp::Messages::AddMessage( MSG::Level level, std::string_view message ) { stream_ << level << message << endmsg; }

void gp::Messages::AddMessage( MSG::Level level, const Position& pos, std::string_view message ) {
  if ( pos.filename() != m_currentFilename ) {
    stream_ << level << "# =======> " << pos.filename() << endmsg;
    m_currentFilename = pos.filename();
  }
  stream_ << level << std::format( "# ({},{}): {}", pos.line(), pos.column(), message ) << endmsg;
}
