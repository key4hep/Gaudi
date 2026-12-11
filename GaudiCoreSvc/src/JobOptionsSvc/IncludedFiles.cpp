// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include "IncludedFiles.h"
#include "Position.h"
#include <assert.h>

namespace gp = Gaudi::Parsers;

bool gp::IncludedFiles::IsIncluded( std::string_view filename ) const { return container_.contains( filename ); }
bool gp::IncludedFiles::AddFile( std::string filename, Position from ) {
  return container_.emplace( std::move( filename ), std::move( from ) ).second;
}
bool gp::IncludedFiles::GetPosition( std::string_view filename, const Position** pos ) const {
  assert( pos );
  auto iter = container_.find( filename );
  if ( iter == container_.end() ) return false;
  *pos = &iter->second;
  return true;
}
