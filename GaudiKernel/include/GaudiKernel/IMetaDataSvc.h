// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
/*
 * IMetaDataSvc.h
 *
 *  Created on: Mar 30, 2015
 *      Author: Ana Trisovic
 */

#pragma once

#include <GaudiKernel/IService.h>
#include <map>
struct IMetaDataSvc : extend_interfaces<IService> {
  DeclareInterfaceID( IMetaDataSvc, 2, 0 );
  virtual std::map<std::string, std::string> getMetaDataMap() const = 0;
};
