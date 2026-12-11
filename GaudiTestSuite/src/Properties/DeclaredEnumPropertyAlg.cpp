// SPDX-FileCopyrightText: 2026 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <Gaudi/Parsers/Enum.h>
#include <Gaudi/Property.h>
#include <Gaudi/TestSuite/TestAlg.h>
#include <GaudiKernel/ToStream.h>
#include <set>
#include <vector>

namespace Gaudi::TestSuite {
  namespace DeclaredEnumProperty {
    GAUDI_DECLARE_ENUM( AccessMode, int, ( Read, 3 ), ( Write, Read + 2 ), ( Update ), ( Append, Write ) )
  } // namespace DeclaredEnumProperty

  class DeclaredEnumPropertyAlg : public TestAlg {
    using AccessMode = DeclaredEnumProperty::AccessMode;

  public:
    using TestAlg::TestAlg;

    StatusCode initialize() override {
      return TestAlg::initialize().andThen( [&] {
        info() << "Mode = " << Utils::toString( m_mode.value() ) << ", Modes = " << Utils::toString( m_modes.value() )
               << ", UniqueModes = " << Utils::toString( m_uniqueModes.value() ) << endmsg;
      } );
    }

    StatusCode execute() override { return StatusCode::SUCCESS; }

  private:
    Property<AccessMode>              m_mode{ this, "Mode", AccessMode::Read };
    Property<std::vector<AccessMode>> m_modes{ this, "Modes", { AccessMode::Read } };
    Property<std::set<AccessMode>>    m_uniqueModes{ this, "UniqueModes", { AccessMode::Update } };
  };

  DECLARE_COMPONENT( DeclaredEnumPropertyAlg )
} // namespace Gaudi::TestSuite
