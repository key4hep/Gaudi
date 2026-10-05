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
#include <bit>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>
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
    const std::size_t word  = ( algsNumber + 63 ) / 64;
    for ( auto& bits : m_trackedBits ) bits.assign( word, 0 );
  }

  StatusCode set( unsigned int iAlgo, State newState );

  void reset() {
    std::fill( m_states.begin(), m_states.end(), INITIAL );
    m_countInState.fill( 0 );
    for ( auto& bits : m_trackedBits ) std::fill( bits.begin(), bits.end(), uint64_t{ 0 } );
    m_countInState[INITIAL] = m_states.size();
  }

  /// check if the collection contains at least one state of requested type
  bool contains( State state ) const { return m_countInState[state] > 0; }

  /// check if the collection contains at least one state of any listed types
  bool containsAny( std::initializer_list<State> l ) const {
    return std::any_of( l.begin(), l.end(), [this]( State s ) { return m_countInState[s] > 0; } );
  }

  template <typename F>
  void forEachInState( State state, F&& f ) const {
    const int idx = trackedIndex( state );
    if ( idx < 0 ) { throw std::invalid_argument( "forEachInState only supports DATAREADY, SCHEDULED, ERROR" ); }

    const std::size_t total = m_countInState[state];
    if ( total == 0 ) return;

    const auto& bits    = m_trackedBits[idx];
    std::size_t visited = 0;
    for ( std::size_t wordIdx = 0; wordIdx < bits.size(); ++wordIdx ) {
      uint64_t word = bits[wordIdx];
      while ( word ) {
        const int bit = std::countr_zero( word );
        word &= word - 1;
        f( static_cast<unsigned int>( wordIdx * 64 + bit ) );
        if ( ++visited == total ) return; // found everything that was there at the start
      }
    }
  }

  const State& operator[]( unsigned int i ) const { return m_states.at( i ); }

  size_t size() const { return m_states.size(); }

  size_t sizeOfSubset( State state ) const { return m_countInState[state]; }

private:
  /// States for which we maintain a fast, bitmask-backed index for forEachInState.
  /// These are the only states ever passed to forEachInState by the scheduler.
  enum class TrackedState : uint8_t { DataReady = 0, Scheduled = 1, Error = 2, NumTracked = 3 };

  /// Map a State to its slot in m_trackedBits, or -1 if that state isn't tracked.
  static constexpr int trackedIndex( State s ) {
    switch ( s ) {
    case DATAREADY:
      return static_cast<int>( TrackedState::DataReady );
    case SCHEDULED:
      return static_cast<int>( TrackedState::Scheduled );
    case ERROR:
      return static_cast<int>( TrackedState::Error );
    default:
      return -1;
    }
  }

  std::vector<State>                                                                 m_states;
  std::array<std::vector<uint64_t>, static_cast<size_t>( TrackedState::NumTracked )> m_trackedBits;
  std::array<std::size_t, MAXVALUE>                                                  m_countInState{};
  SmartIF<IMessageSvc>                                                               m_MS;

  MsgStream log() { return { m_MS, "AlgsExecutionStates" }; }

  void moveBit( unsigned int iAlgo, State from, State to ) {
    const int f = trackedIndex( from );
    const int t = trackedIndex( to );
    if ( f < 0 && t < 0 ) return; // neither is tracked, nothing to do

    const std::size_t word = iAlgo / 64;
    const uint64_t    mask = uint64_t{ 1 } << ( iAlgo % 64 );
    if ( f >= 0 ) m_trackedBits[f][word] &= ~mask;
    if ( t >= 0 ) m_trackedBits[t][word] |= mask;
  }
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
