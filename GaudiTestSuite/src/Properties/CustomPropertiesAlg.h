// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once
// Include files
// from Gaudi
#include <Gaudi/TestSuite/TestAlg.h>

#include <unordered_map>

namespace Gaudi {
  namespace TestSuite {
    /** @class CustomPropertiesAlg CustomPropertiesAlg.h Properties/CustomPropertiesAlg.h
     *
     * Example on how to use custom property types.
     *
     * @author Marco Clemencic
     * @date 14/11/2014
     */
    class CustomPropertiesAlg : public TestAlg {
    public:
      /// Standard constructor
      using TestAlg::TestAlg;

      StatusCode initialize() override; ///< Algorithm initialization
      StatusCode execute() override;    ///< Algorithm execution
      StatusCode finalize() override;   ///< Algorithm finalization
    private:
      Gaudi::Property<std::unordered_map<std::string, std::string>> m_unorderedMap{ this, "UnorderedMap" };
    };
  } // namespace TestSuite
} // namespace Gaudi
