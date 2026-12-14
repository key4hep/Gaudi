// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/IInterface.h>

#include <random>

namespace Gaudi::Example::TinyExperiment {

  struct IRandomGenSvc : virtual IInterface {
    DeclareInterfaceID( IRandomGenSvc, 1, 0 );
    /**
     * return a random engine seeded based on the given context
     */
    virtual std::default_random_engine getEngine( unsigned long context ) const = 0;
  };

} // namespace Gaudi::Example::TinyExperiment
