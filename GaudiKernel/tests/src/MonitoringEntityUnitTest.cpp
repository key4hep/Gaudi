// SPDX-FileCopyrightText: 2022 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <Gaudi/Accumulators.h>
#include <nlohmann/json.hpp>
#include <optional>
#include <string>
#include <utility>

// Catch2 v3
#include <catch2/catch_test_macros.hpp>

namespace {
  /// Mock helpers to be able to invoke counters auto registering constructor.
  Gaudi::Monitoring::Hub localHub;
  struct MiniSink : Gaudi::Monitoring::Hub::Sink {
    MiniSink() { localHub.addSink( this ); }
    ~MiniSink() { localHub.removeSink( this ); }
    void registerEntity( Gaudi::Monitoring::Hub::Entity ent ) override { entity.emplace( std::move( ent ) ); }
    void removeEntity( Gaudi::Monitoring::Hub::Entity const& ) override {}
    std::optional<Gaudi::Monitoring::Hub::Entity> entity;
  };
  struct DummyData {
    friend void to_json( nlohmann::json& j, DummyData const& ) {
      j = { { "type", "DummyData" }, { "data", "dummy data" } };
    }
  };
} // namespace

TEST_CASE( "Gaudi::Monitoring::Hub::Entity" ) {
  using namespace Gaudi::Accumulators;
  using Gaudi::Monitoring::Hub;

  Counter<>   c;
  Hub::Entity e( "algo", "counter", c.typeString, c );
  DummyData   d;
  Hub::Entity de( "owner", "dummy", "DummyData", d );

  SECTION( "basics" ) {
    CHECK( e.component == "algo" );
    CHECK( e.name == "counter" );
    CHECK( e.type == c.typeString );
    CHECK( e.typeIndex() == std::type_index{ typeid( c ) } );

    CHECK( de.component == "owner" );
    CHECK( de.name == "dummy" );
    CHECK( de.type == "DummyData" );
    CHECK( de.typeIndex() == std::type_index{ typeid( d ) } );
  }
  SECTION( "serialize to JSON" ) {
    CHECK( nlohmann::json( c ) == nlohmann::json( e ) );
    CHECK( nlohmann::json( d ) == nlohmann::json( de ) );
    c += 5;
    CHECK( nlohmann::json( c ) == nlohmann::json( e ) );
  }
  SECTION( "simple merge" ) {
    SECTION( "from Entity" ) {
      CHECK( c.nEntries() == 0 );
      c += 5;
      CHECK( c.nEntries() == 5 );
      Counter<> other;
      other += 10;
      CHECK( other.nEntries() == 10 );
      Hub::Entity other_entity( "", "", other.typeString, other );
      mergeAndReset( e, other_entity );
      CHECK( c.nEntries() == 15 );
    }
  }
  SECTION( "no merge" ) {
    SECTION( "from Entity" ) {
      DummyData   other;
      Hub::Entity other_entity( "", "", de.type, other );
      mergeAndReset( de, other_entity );
      // we just check there is no error
    }
    SECTION( "invalid data" ) { CHECK_THROWS( mergeAndReset( e, de ) ); }
  }
}
