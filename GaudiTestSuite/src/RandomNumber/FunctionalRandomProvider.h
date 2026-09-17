/***********************************************************************************\
* (c) Copyright 2026 CERN for the benefit of the LHCb and ATLAS collaborations       *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
#pragma once

// Synthetic seeding policy for examples of the public RNG handle.
#include <Gaudi/Functional/RandomServiceHandle.h>
#include <GaudiKernel/EventContext.h>
#include <GaudiKernel/RndmGenerators.h>
#include <array>
#include <concepts>
#include <cstdint>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

namespace Gaudi::TestSuite::Providers {
  using namespace Gaudi::Functional::Random;
  // Test-only event identity and named-stream seeding. Service ownership comes
  // from the independently composed public PooledRandom base extension.
  template <typename Base>
  class SyntheticRandomSeeds : public Base {
  public:
    using Base::Base;
    std::vector<long> getSeeds( EventContext const& ctx, RandomStream stream ) const {
      return { randomSeed( ctx.evt(), this->name(), this->randomStreamName( stream ) ), 0 };
    }

  protected:
    // Pure helper shared with derived policies and their serial references.
    static long randomSeed( std::size_t event, std::string_view algorithm, std::string_view stream ) {
      // Stable hashing, unlike std::hash. A production seed policy should use
      // run/event identity; ctx.evt() suffices for this synthetic event source.
      std::uint64_t seed = 14695981039346656037ULL;
      for ( auto          parts = std::array{ algorithm, std::string_view{ "/" }, stream };
            unsigned char c : parts | std::views::join )
        seed = ( seed ^ c ) * 1099511628211ULL;
      return 1 + ( seed + event * 104729ULL ) % 900000000ULL;
    }
  };

} // namespace Gaudi::TestSuite::Providers
