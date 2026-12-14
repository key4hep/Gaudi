// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
/// Test file used to check if the new Plugin Service is able to handle the
/// strings used in the old one.
/// For example the class PluginServiceTest::MyAlg was identified by the string
/// "PluginServiceTest__MyAlg".

#include <GaudiKernel/Algorithm.h>

#include <string>
#include <vector>

namespace PluginServiceTest {
  class MyAlg : public Algorithm {
  public:
    using Algorithm::Algorithm;

    StatusCode execute() override { return StatusCode::SUCCESS; }
  };

  template <class T1, class T2>
  class MyTemplatedAlg : public Algorithm {
  public:
    using Algorithm::Algorithm;

    StatusCode execute() override { return StatusCode::SUCCESS; }
  };
} // namespace PluginServiceTest

DECLARE_COMPONENT( PluginServiceTest::MyAlg )
namespace {
  typedef PluginServiceTest::MyTemplatedAlg<int&, double*> _dummy;
}
DECLARE_COMPONENT( _dummy )
