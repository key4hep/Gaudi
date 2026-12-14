// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "Position.h"
#include <GaudiKernel/MsgStream.h>
#include <string>
#include <string_view>

namespace Gaudi {
  namespace Parsers {
    class Messages final {
    public:
      Messages( MsgStream& stream ) : stream_( stream ) {}
      // Messages(const MsgStream& stream):stream_(stream){}
      void AddInfo( std::string_view info ) { AddMessage( MSG::INFO, info ); }

      void AddWarning( std::string_view warning ) { AddMessage( MSG::WARNING, warning ); }

      void AddError( std::string_view error ) { AddMessage( MSG::ERROR, error ); }

      void AddInfo( const Position& pos, std::string_view info ) { AddMessage( MSG::INFO, pos, info ); }

      void AddWarning( const Position& pos, std::string_view warning ) { AddMessage( MSG::WARNING, pos, warning ); }

      void AddError( const Position& pos, std::string_view error ) { AddMessage( MSG::ERROR, pos, error ); }

    private:
      void AddMessage( MSG::Level level, std::string_view message );

      void AddMessage( MSG::Level level, const Position& pos, std::string_view message );

    private:
      MsgStream& stream_;
      /// Name of last printed filename.
      std::string m_currentFilename;
    };
  } // namespace Parsers
} // namespace Gaudi
