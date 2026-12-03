/***********************************************************************************\
* (c) Copyright 2026 CERN for the benefit of the LHCb and ATLAS collaborations        *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE IncidentSvc
#include <boost/test/unit_test.hpp>

#include <GaudiKernel/Bootstrap.h>
#include <GaudiKernel/GaudiException.h>
#include <GaudiKernel/IAppMgrUI.h>
#include <GaudiKernel/IIncidentListener.h>
#include <GaudiKernel/IIncidentSvc.h>
#include <GaudiKernel/ISvcLocator.h>
#include <GaudiKernel/Incident.h>
#include <GaudiKernel/SmartIF.h>
#include <functional>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {
  struct Listener final : implements<IIncidentListener> {
    std::function<void()> callback;
    void                  handle( const Incident& ) override { callback(); }
  };

  struct Fixture {
    SmartIF<ISvcLocator>  locator{ Gaudi::createApplicationMgr() };
    SmartIF<IIncidentSvc> incidents{ locator->service( "IncidentSvc/ExceptionDispatchTest" ) };
    Listener              listener, inner, tail;
    Fixture() { BOOST_REQUIRE( incidents ); }
    ~Fixture() { incidents->removeListener( nullptr ); }
  };

  struct DerivedGaudiException : GaudiException {
    DerivedGaudiException() : GaudiException{ "listener failure", "test", StatusCode::FAILURE } {}
  };
} // namespace

BOOST_FIXTURE_TEST_CASE( rethrow_preserves_standard_exception_type, Fixture ) {
  listener.callback = [] { throw std::runtime_error{ "listener failure" }; };
  incidents->addListener( &listener, "Failure", 0, true );
  BOOST_CHECK_EXCEPTION( incidents->fireIncident( Incident{ "test", "Failure" } ), std::runtime_error,
                         []( const auto& error ) { return std::string_view{ error.what() } == "listener failure"; } );
}

BOOST_FIXTURE_TEST_CASE( rethrow_preserves_gaudi_exception_type, Fixture ) {
  listener.callback = [] { throw DerivedGaudiException{}; };
  incidents->addListener( &listener, "Failure", 0, true );
  BOOST_CHECK_THROW( incidents->fireIncident( Incident{ "test", "Failure" } ), DerivedGaudiException );
}

BOOST_FIXTURE_TEST_CASE( removal_after_throw_does_not_access_destroyed_incident, Fixture ) {
  listener.callback = [] { throw 42; };
  const std::string type( 128, 'x' );
  incidents->addListener( &listener, type, 0, true );
  {
    auto incident = std::make_unique<Incident>( "test", type );
    BOOST_CHECK_THROW( incidents->fireIncident( *incident ), int );
  }
  incidents->removeListener( &listener, type );
  std::vector<IIncidentListener*> remaining;
  incidents->getListeners( remaining, type );
  BOOST_CHECK( remaining.empty() );
}

BOOST_FIXTURE_TEST_CASE( nested_dispatch_restores_outer_removal_protection, Fixture ) {
  for ( bool throws : { false, true } ) {
    auto&    outer = listener;
    unsigned calls = 0;
    inner.callback = [throws] {
      if ( throws ) throw 42;
    };
    outer.callback = [&] {
      try {
        incidents->fireIncident( Incident{ "test", "Inner" } );
      } catch ( int ) {}
      incidents->removeListener( &outer, "Outer" );
      // Removal of the active listener must be deferred until the loop finishes.
      std::vector<IIncidentListener*> active;
      incidents->getListeners( active, "Outer" );
      BOOST_CHECK_EQUAL( active.size(), 2 );
    };
    tail.callback = [&] { ++calls; };
    incidents->addListener( &outer, "Outer", 1 );
    incidents->addListener( &tail, "Outer" );
    incidents->addListener( &inner, "Inner", 0, true );
    incidents->fireIncident( Incident{ "test", "Outer" } );
    incidents->fireIncident( Incident{ "test", "Outer" } );
    BOOST_CHECK_EQUAL( calls, 2 );
    incidents->removeListener( nullptr );
  }
}
