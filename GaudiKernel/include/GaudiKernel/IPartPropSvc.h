// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/IService.h>
#include <map>

namespace HepPDT {
  class ParticleDataTable;
  class ProcessUnknownID;
} // namespace HepPDT

/* @class IPartPropSvc IPartPropSvc.h GaudiKernel/IPartPropSvc.h

    This class is an interface to the PartPropSvc.

    @author Charles Leggett

*/
class IPartPropSvc : virtual public IService {

public:
  /// InterfaceID
  DeclareInterfaceID( IPartPropSvc, 2, 0 );

  virtual HepPDT::ParticleDataTable* PDT()                                                                      = 0;
  virtual void                       setUnknownParticleHandler( HepPDT::ProcessUnknownID*, const std::string& ) = 0;
};
