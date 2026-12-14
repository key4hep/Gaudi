// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Include files

#include <string>
#include <vector>

// from Gaudi
#include <GaudiKernel/Algorithm.h>

/** @class ReadTES ReadTES.h
 *
 *
 *  @author Marco Cattaneo
 *  @date   2008-11-03
 */
class ReadTES : public Algorithm {
public:
  /// Standard constructor
  using Algorithm::Algorithm;

  StatusCode initialize() override; ///< Algorithm initialization
  StatusCode execute() override;    ///< Algorithm execution

protected:
private:
  Gaudi::Property<std::vector<std::string>> m_locations{ this, "Locations", {}, "Locations to read" };
};
