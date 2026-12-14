// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/NTuple.h>
#include <GaudiKernel/Selector.h>

/// Selector Initialisation
StatusCode NTuple::Selector::initialize( NTuple::Tuple* /* nt */ ) { return StatusCode::SUCCESS; }

/// Overloaded callback from SelectStatement
bool NTuple::Selector::operator()( void* nt ) {
  DataObject* p      = static_cast<DataObject*>( nt );
  bool        result = false;
  try {
    NTuple::Tuple* tuple = dynamic_cast<NTuple::Tuple*>( p );
    if ( tuple ) {
      if ( m_firstCall ) {
        m_status    = initialize( tuple );
        m_firstCall = false;
      }
      if ( m_status.isSuccess() ) { result = this->operator()( tuple ); }
    }
  } catch ( ... ) {}
  return result;
}

/// Specialized overload for N-tuples
bool NTuple::Selector::operator()( NTuple::Tuple* /* nt */ ) { return true; }
