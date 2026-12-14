// SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <Gaudi/NTuple/Writer.h>
#include <numeric>
#include <tuple>

namespace Gaudi::TestSuite::NTuple {
  struct NTupleSimpleWriter_V : Gaudi::NTuple::SimpleWriter<std::tuple<int, size_t, float>( const std::vector<int>& )> {
    NTupleSimpleWriter_V( const std::string& name, ISvcLocator* svcLoc )
        : SimpleWriter( name, svcLoc, { "InputLocation", "MyVector" } ) {}

    void operator()( std::vector<int> const& vector ) const override {
      for ( size_t index = 0; auto& v : vector ) { fillTree( { v, index++, std::rand() % 20 } ); }
    }
  };

  DECLARE_COMPONENT( NTupleSimpleWriter_V )

  struct NTupleWriter_V : Gaudi::NTuple::Writer<std::tuple<int, size_t, float>( const std::vector<int>& )> {
    NTupleWriter_V( const std::string& name, ISvcLocator* svcLoc )
        : Writer( name, svcLoc, { "InputLocation", "MyVector" } ) {}

    std::tuple<int, size_t, float> transform( const std::vector<int>& vector ) const override {
      return std::make_tuple( std::accumulate( vector.begin(), vector.end(), 0 ), vector.size(), std::rand() % 20 );
    }
  };

  DECLARE_COMPONENT( NTupleWriter_V )

} // namespace Gaudi::TestSuite::NTuple
