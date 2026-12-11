// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/Algorithm.h>
#include <GaudiKernel/ServiceHandle.h>
#if HEPPDT_VERSION_MAJOR == 2
#  include <HepPDT/CommonParticleData.hh>
#endif
#if HEPPDT_VERSION_MAJOR == 3
#  include <HepPDT/ParticleData.hh>
namespace HepPDT {
  using CommonParticleData = ParticleData;
}
#endif
#include <HepPDT/ProcessUnknownID.hh>

class IPartPropSvc;

class PartPropExa : public Algorithm {

public:
  using Algorithm::Algorithm;
  StatusCode initialize() override;
  StatusCode execute() override;

private:
  ServiceHandle<IPartPropSvc> m_pps{ this, "PartPropSvc", "PartPropSvc" };
};

namespace HepPDT {
  class TestUnknownID : public ProcessUnknownID {
  public:
    TestUnknownID() = default;

    CommonParticleData* processUnknownID( ParticleID, const ParticleDataTable& pdt ) override;
  };
} // namespace HepPDT
