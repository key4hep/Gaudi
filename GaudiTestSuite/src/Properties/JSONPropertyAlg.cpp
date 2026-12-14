// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <Gaudi/Property.h>
#include <GaudiKernel/Algorithm.h>
#include <nlohmann/json.hpp>

class JSONPropertyAlg final : public Algorithm {
public:
  using Algorithm::Algorithm;

  StatusCode execute() override { return StatusCode::SUCCESS; }

private:
  Gaudi::Property<nlohmann::json> m_json{ this, "JSON", nlohmann::json::object() };
};

DECLARE_COMPONENT( JSONPropertyAlg )
