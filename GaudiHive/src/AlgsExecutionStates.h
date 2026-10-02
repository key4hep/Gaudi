/***********************************************************************************\
* (c) Copyright 1998-2026 CERN for the benefit of the LHCb and ATLAS collaborations *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
#pragma once

// Framework includes
#include <GaudiKernel/MsgStream.h>
#include <GaudiKernel/Service.h>

// STL includes
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <ostream>
#include <string>
#include <vector>

//---------------------------------------------------------------------------

/**@class AlgsExecutionStates AlgsExecutionStates.h GaudiKernel/AlgsExecutionStates.h
 *
 *  The AlgsExecutionStates encodes the state machine for the execution of
 *  algorithms within a single event. It is used by the concurrent schedulers
 *
    @author  Benedikt Hegner
 *  @author  Danilo Piparo
 *  @version 1.0
 */
class AlgsExecutionStates final {
public:
  /// Execution states of the algorithms
  /// Must have contiguous integer values 0, 1... N
  enum State : uint8_t {
    INITIAL      = 0,
    CONTROLREADY = 1,
    DATAREADY    = 2,
    RESOURCELESS = 3,
    SCHEDULED    = 4,
    EVTACCEPTED  = 5,
    EVTREJECTED  = 6,
    ERROR        = 7,
    MAXVALUE     = 8 // Allows loop over all states
  };

  AlgsExecutionStates( unsigned int algsNumber, SmartIF<IMessageSvc> MS )
      : m_states( algsNumber, INITIAL ), m_MS( std::move( MS ) ) {
    m_countInState[INITIAL] = algsNumber;
  }

  StatusCode set( unsigned int iAlgo, State newState );

  void reset() {
    std::fill( m_states.begin(), m_states.end(), INITIAL );

    m_countInState.fill( 0 );
    m_countInState[INITIAL] = m_states.size();
  }

  /// check if the collection contains at least one state of requested type
  bool contains( State state ) const { return m_countInState[state] > 0; }

  /// check if the collection contains at least one state of any listed types
  bool containsAny( std::initializer_list<State> l ) const {
    return std::any_of( l.begin(), l.end(), [this]( State s ) { return m_countInState[s] > 0; } );
  }

  /// invoke f for every algorithm currently in the given state  template <typename F>
  template <typename F>
  void forEachInState( State state, F&& f ) const {
    for ( unsigned int i = 0; i < m_states.size(); ++i )
      if ( m_states[i] == state ) f( i );
  }

  const State& operator[]( unsigned int i ) const { return m_states.at( i ); }

  size_t size() const { return m_states.size(); }

  size_t sizeOfSubset( State state ) const { return m_countInState[state]; }

private:
  std::vector<State>                m_states;
  std::array<std::size_t, MAXVALUE> m_countInState{}; ///< count per state, kept in sync by set()/reset()
  SmartIF<IMessageSvc>              m_MS;

  MsgStream log() { return { m_MS, "AlgsExecutionStates" }; }
};

/// Streaming of State values
inline std::ostream& operator<<( std::ostream& s, AlgsExecutionStates::State x ) {
  using State = AlgsExecutionStates::State;
  switch ( x ) {
  case State::INITIAL:
    s << "INITIAL";
    break;
  case State::CONTROLREADY:
    s << "CONTROLREADY";
    break;
  case State::DATAREADY:
    s << "DATAREADY";
    break;
  case State::RESOURCELESS:
    s << "RESOURCELESS";
    break;
  case State::SCHEDULED:
    s << "SCHEDULED";
    break;
  case State::EVTACCEPTED:
    s << "EVTACCEPTED";
    break;
  case State::EVTREJECTED:
    s << "EVTREJECTED";
    break;
  case State::ERROR:
    s << "ERROR";
    break;
  default:
    s << "UNKNOWN";
  }
  return s;
}
