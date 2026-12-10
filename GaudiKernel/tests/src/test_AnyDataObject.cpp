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
#include <GaudiKernel/AnyDataWrapper.h>
#include <GaudiKernel/DataObjectHandle.h>
#include <array>
#include <concepts>
#include <list>
#include <memory_resource>
#include <span>
#include <vector>

namespace {
  using Span             = std::span<const int* const>;
  using StoredSpanHandle = DataObjectReadHandle<Span>;
  static_assert( requires( const StoredSpanHandle& stored, const EventContext& ctx ) {
    { stored.get() } -> std::same_as<Span*>;
    { stored.get( ctx ) } -> std::same_as<Span*>;
    { stored.getView( ctx ) } -> std::same_as<Span>;
  } );
} // namespace

// Catch2 v3
#include <catch2/catch_test_macros.hpp>

TEST_CASE( "AnyDataWrapper simple wrapper test", "[AnyDataObject]" ) {
  auto adw = AnyDataWrapper<int>( 42 );
  CHECK( adw.getData() == 42 );

  int myval = 43;
  {
    auto adw2 = AnyDataWrapper<int>( std::move( myval ) );
    CHECK( adw2.getData() == 43 );
  }
}

TEST_CASE( "AnyDataWrapper vector wrapper test", "[AnyDataObject]" ) {
  using V     = std::vector<int>;
  using VSize = V::size_type;

  SECTION( "Test move of a vector" ) {
    auto  adw = AnyDataWrapper<V>( { 1, 2, 3, 4 } );
    VSize s4( 4 );
    CHECK( ( adw.getData() ).size() == s4 );
  }

  SECTION( "Making sure that the vector is copied" ) {
    V myvector{ 1, 2, 3, 4 };
    CHECK( myvector.size() == static_cast<VSize>( 4 ) );

    auto adw = AnyDataWrapper<V>( std::move( myvector ) );

    CHECK( ( adw.getData() ).size() == static_cast<VSize>( 4 ) );
    CHECK( myvector.size() == static_cast<VSize>( 0 ) );
  }

  SECTION( "Trying with std::unique_ptr" ) {
    auto myvector = std::make_unique<V>( V{ 1, 2, 3, 4 } );
    auto adw      = AnyDataWrapper<decltype( myvector )>( std::move( myvector ) );
    CHECK( ( adw.getData() )->size() == static_cast<VSize>( 4 ) );
  }
}

TEST_CASE( "AnyDataWrapper spans hide container and allocator types", "[AnyDataObject]" ) {
  auto check = []( const AnyDataWrapperBase& wrapper ) {
    auto storage = dynamic_cast<const ContiguousView<int>*>( &wrapper );
    REQUIRE( storage );
    auto view = storage->view();
    REQUIRE( view.size() == 3 );
    CHECK( view[0] == 1 );
    CHECK( view[2] == 3 );
    CHECK_FALSE( dynamic_cast<const ContiguousView<unsigned>*>( &wrapper ) );
    CHECK_FALSE( dynamic_cast<const ContiguousView<double>*>( &wrapper ) );
  };
  AnyDataWrapper<std::vector<int>>      vector{ { 1, 2, 3 } };
  AnyDataWrapper<std::pmr::vector<int>> allocated{ std::pmr::vector<int>{ 1, 2, 3 } };
  AnyDataWrapper<std::array<int, 3>>    array{ { 1, 2, 3 } };
  AnyDataWrapper<std::span<const int>>  span{ std::span<const int>{ array.getData() } };
  check( vector );
  check( allocated );
  check( array );
  check( span );
  CHECK( vector.view().data() == vector.getData().data() );
  CHECK( allocated.view().data() == allocated.getData().data() );
  CHECK( array.view().data() == array.getData().data() );
  CHECK( span.view().data() == array.getData().data() );
}

TEST_CASE( "AnyDataWrapper distinguishes empty storage from unsupported storage", "[AnyDataObject]" ) {
  AnyDataWrapper<std::vector<int>> empty{ {} };
  CHECK( empty.view().empty() );
  AnyDataWrapper<std::array<int, 0>> array{ {} };
  CHECK( array.view().empty() );
  auto unsupported = []( const AnyDataWrapperBase& wrapper ) {
    CHECK_FALSE( dynamic_cast<const ContiguousView<int>*>( &wrapper ) );
    CHECK_FALSE( dynamic_cast<const ContiguousView<bool>*>( &wrapper ) );
  };
  AnyDataWrapper<std::vector<bool>> bits{ { true, false } };
  unsupported( bits );
  AnyDataWrapper<std::list<int>> list{ { 1, 2 } };
  unsupported( list );
  AnyDataWrapper<int> scalar{ 42 };
  unsupported( scalar );
}
