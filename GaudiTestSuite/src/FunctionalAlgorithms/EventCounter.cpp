// SPDX-FileCopyrightText: 2023 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <Gaudi/Accumulators.h>
#include <Gaudi/Functional/Consumer.h>

namespace Gaudi::TestSuite {
  struct EventCounter final : Gaudi::Functional::Consumer<void()> {
    using Consumer::Consumer;

    void operator()() const override { ++m_count; }

    mutable Gaudi::Accumulators::Counter<> m_count{ this, "count" };
  };
  DECLARE_COMPONENT( EventCounter );
} // namespace Gaudi::TestSuite
