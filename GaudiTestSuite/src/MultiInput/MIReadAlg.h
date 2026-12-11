// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Framework include files
#include "MIHelpers.h"
#include <GaudiKernel/Algorithm.h>
#include <RootCnv/RootAddress.h>

#include <vector>

namespace Gaudi {
  namespace TestSuite {
    namespace MultiInput {
      /** Simple algorithm used to read data from two files. */
      class ReadAlg : public ::Algorithm {
      public:
        using Algorithm::Algorithm;
        /// Initialize
        StatusCode initialize() override;
        /// Event callback
        StatusCode execute() override;

      private:
        Gaudi::Property<std::string> m_addressfile{
            this, "AddressesFile", {}, "File containing the address details of the extra data." };
        /// Address details for the data to be added to the main event.
        std::vector<RootAddressArgs> m_addresses;
        size_t                       m_count = 0;
      };
    } // namespace MultiInput
  } // namespace TestSuite
} // namespace Gaudi
