// SPDX-FileCopyrightText: 2025 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/SmartRef.h>
#include <utility>

// Catch2 v3
#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

TEST_CASE( "SmartRef comparison" ) {
  SmartRef<DataObject> ref;
  DataObject*          other = nullptr;
  DataObject           data;

  CHECK( ref == other );
  CHECK( other == ref );

  CHECK( ref == const_cast<const DataObject*>( other ) );

  CHECK( ref != &data );
  CHECK( &data != ref );

  SmartRef<DataObject> ref2;
  CHECK( ref == ref2 );
  CHECK( ref2 == ref );
  CHECK( std::as_const( ref ) == ref2 );
  CHECK( std::as_const( ref ) == std::as_const( ref2 ) );
  CHECK( !( ref != ref2 ) );
}
