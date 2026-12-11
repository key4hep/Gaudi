// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/IChronoSvc.h>
#include <GaudiKernel/IService.h>
#include <GaudiKernel/IStatSvc.h>
#include <iostream>
#include <string>

/** @class IChronoStatSvc IChronoStatSvc.h GaudiKernel/IChronoStatSvc.h
 *
 *  The IChronoStatSvc is the interface implemented by the ChronoStatService.
 *  This interface is used by any algorithm or services wanting to study
 *  its own performance and CPU consumption and some statistical computation
 *
 *  @see IChronoSvc
 *  @see IStatSvc
 *
 *  @author Vanya BELYAEV ibelyaev@physics.syr.edu
 *         (inspired by Mauro VILLA's codes used within ARTE framework )
 *
 *  @date December 1, 1999
 *  @date 2007-07-08
 */
class IChronoStatSvc : virtual public extend_interfaces<IService, IChronoSvc, IStatSvc> {
public:
  /// InterfaceID
  DeclareInterfaceID( IChronoStatSvc, 6, 0 );
};
