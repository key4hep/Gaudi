/***********************************************************************************\
* (c) Copyright 2023-2026 CERN for the benefit of the LHCb and ATLAS collaborations *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
#include <Gaudi/Auditor.h>
#include <GaudiKernel/IIncidentListener.h>
#include <GaudiKernel/IIncidentSvc.h>
#include <GaudiKernel/SmartIF.h>
#include <chrono>
#include <cstdint>
#include <format>
#include <mutex>
#include <ranges>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <vector>

struct AlgTimingAuditor final : extends<Gaudi::Auditor, IIncidentListener> {
  using base_class::base_class;

  StatusCode initialize() override {
    return base_class::initialize().andThen( [&]() {
      m_incSvc = service( "IncidentSvc" );
      if ( m_incSvc ) {
        m_incSvc->addListener( this, IncidentType::BeginEvent );
        m_incSvc->addListener( this, IncidentType::EndEvent );
        auto lock = std::scoped_lock{ m_mutex };
        ++m_currentDepth;
      } else {
        debug() << "no IncidentSvc, I cannot measure overall event processing time" << endmsg;
      }
    } );
  }

  void before( std::string const& evt, std::string const& alg, EventContext const& ) override {
    auto lock = std::scoped_lock{ m_mutex };
    if ( evt == Gaudi::IAuditor::Initialize ) {
      stats( alg ); // this implicitly adds the algorithm to the list of known ones
      ++m_currentDepth;
    } else if ( evt == Gaudi::IAuditor::Execute ) {
      stats( alg ).start();
    } else if ( evt == Gaudi::IAuditor::Suspension ) {
      stats( alg ).suspend();
    }
  }

  void after( std::string const& evt, std::string const& alg, EventContext const&, const StatusCode& ) override {
    auto lock = std::scoped_lock{ m_mutex };
    if ( evt == Gaudi::IAuditor::Initialize ) {
      --m_currentDepth;
    } else if ( evt == Gaudi::IAuditor::Execute ) {
      stats( alg ).stop();
    } else if ( evt == Gaudi::IAuditor::Suspension ) {
      stats( alg ).resume();
    }
  }

  void handle( const Incident& i ) override {
    auto lock = std::scoped_lock{ m_mutex };
    if ( IncidentType::BeginEvent == i.type() ) {
      m_eventLoopStats.start();
    } else if ( IncidentType::EndEvent == i.type() ) {
      m_eventLoopStats.stop();
    }
  }

  StatusCode finalize() override {
    using ms = std::chrono::duration<float, std::milli>;
    using s  = std::chrono::duration<float>;
    // clang-format off
    info() << "----------------------------------------------------------------------------------------------------|" << endmsg;
    info() << "Algorithm                      | exec (ms) |   count   | total (s) | active (ms) | active total (s) " << endmsg;
    info() << "----------------------------------------------------------------------------------------------------|" << endmsg;
    // clang-format on
    {
      auto lock = std::scoped_lock{ m_mutex };
      if ( m_incSvc ) {
        const auto count      = m_eventLoopStats.count;
        const auto total_time = m_eventLoopStats.total_time;

        info() << std::format( "{:<30.30} | {:9.4} | {:9} | {:9.4} | {:11} | {:16}", "EVENT LOOP",
                               count ? ms( total_time ).count() / count : 0.f, count, s( total_time ).count(), "-",
                               "-" )
               << endmsg;
      }
      std::vector<std::pair<std::string, std::size_t>> offsets{ begin( m_offsets ), end( m_offsets ) };
      std::ranges::sort( offsets, []( auto& a, auto& b ) { return a.second < b.second; } );
      for ( const auto& [name, offset] : offsets ) {
        std::string indented_name = std::string( m_depths[offset], ' ' ) + name;
        const auto  count         = m_stats[offset].count;
        const auto  total_time    = m_stats[offset].total_time;
        const auto  active_time   = m_stats[offset].active_time();
        info() << std::format( "{:<30.30} | {:9.4} | {:9} | {:9.4} | {:11.4} | {:16.4}", indented_name,
                               count ? ms( total_time ).count() / count : 0.f, count, s( total_time ).count(),
                               count ? ms( active_time ).count() / count : 0.f, s( active_time ).count() )
               << endmsg;
      }
    }
    // clang-format off
    info() << "----------------------------------------------------------------------------------------------------" << endmsg;
    // clang-format on
    if ( m_incSvc ) {
      m_incSvc->removeListener( this, IncidentType::BeginEvent );
      m_incSvc->removeListener( this, IncidentType::EndEvent );
      m_incSvc.reset();
    }
    return base_class::finalize();
  }

  using clock_t = std::conditional_t<std::chrono::high_resolution_clock::is_steady, std::chrono::high_resolution_clock,
                                     std::chrono::steady_clock>;

  struct stats_t {
    clock_t::duration   total_time{};
    std::size_t         count{};
    clock_t::time_point started{};
    clock_t::duration   total_inactive_time{};
    clock_t::time_point suspended{};

    void start() { started = clock_t::now(); }
    void suspend() { suspended = clock_t::now(); }
    void resume() { total_inactive_time += clock_t::now() - suspended; }
    void stop() {
      total_time += clock_t::now() - started;
      ++count;
    }
    clock_t::duration active_time() const { return total_time - total_inactive_time; }
  };

  stats_t& stats( std::string const& alg ) {
    if ( auto it = m_offsets.find( alg ); it != end( m_offsets ) ) {
      return m_stats[it->second];
    } else {
      m_depths.push_back( m_currentDepth );
      m_stats.emplace_back();
      m_offsets[alg] = m_stats.size() - 1;
      return m_stats.back();
    }
  }

  SmartIF<IIncidentSvc> m_incSvc;

  std::mutex                                   m_mutex;
  std::unordered_map<std::string, std::size_t> m_offsets;
  std::vector<std::uint16_t>                   m_depths;
  std::vector<stats_t>                         m_stats;
  stats_t                                      m_eventLoopStats;
  std::uint16_t                                m_currentDepth{ 0 };
};

DECLARE_COMPONENT( AlgTimingAuditor )
