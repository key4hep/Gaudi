// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/IService.h>

#include <string>

class EventContext;
struct TimelineEvent;

class ITimelineSvc : virtual public IService {

public:
  /// InterfaceID
  DeclareInterfaceID( ITimelineSvc, 2, 0 );

  /// RAII helper to record timeline events
  class TimelineRecorder final {
  public:
    TimelineRecorder() = default;
    // Construct a TimelineRecorder with an empty record object, algorithm name, and event context
    TimelineRecorder( TimelineEvent& record, std::string alg, const EventContext& ctx );
    // Construct a TimelineRecorder with a record object with pre-filled algorithm name and event context
    TimelineRecorder( TimelineEvent& record );

    TimelineRecorder( const TimelineRecorder& )            = delete;
    TimelineRecorder& operator=( const TimelineRecorder& ) = delete;
    TimelineRecorder( TimelineRecorder&& other ) : m_record{ std::exchange( other.m_record, nullptr ) } {}

    TimelineRecorder& operator=( TimelineRecorder&& other ) {
      m_record = std::exchange( other.m_record, nullptr );
      return *this;
    }

    ~TimelineRecorder();

  private:
    TimelineEvent* m_record = nullptr;
  };

  virtual TimelineRecorder getRecorder( std::string alg, const EventContext& ctx ) = 0;
  // Augment a partially pre-filled TimelineEvent object with matching info
  [[deprecated( "Use getFirstMatching or getLastMatching instead" )]] virtual bool
  getTimelineEvent( TimelineEvent& ) const = 0;
  // Augment a partially pre-filled TimelineEvent object with matching info. If there are multiple events for the same
  // algorithm and event context, the first one (by start time) is returned.
  virtual bool getFirstMatching( TimelineEvent& ) const = 0;
  // Augment a partially pre-filled TimelineEvent object with matching info. If there are multiple events for the same
  // algorithm and event context, the first one (by start time) is returned.
  virtual bool getLastMatching( TimelineEvent& ) const = 0;
  virtual bool isEnabled() const                       = 0;
};
