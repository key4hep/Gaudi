// SPDX-FileCopyrightText: 2023 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/finally.h>
#include <string>

// Catch2 v3
#include <catch2/catch_template_test_macros.hpp>
#include <catch2/catch_test_macros.hpp>

TEST_CASE( "finally" ) {
  std::string store = "initial";
  {
    CHECK( store == "initial" );
    auto f = finally( [&store]() { store = "final"; } );
    store  = "temporary";
    CHECK( store == "temporary" );
  }
  CHECK( store == "final" );
}
