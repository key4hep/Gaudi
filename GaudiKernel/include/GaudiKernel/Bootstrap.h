// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <string>

class IAppMgrUI;
class ISvcLocator;
class IInterface;

/** @class Gaudi Bootstrap.h GaudiKernel/Bootstrap.h

    This is a number of static methods for bootstrapping the Gaudi framework

    @author Pere Mato
*/

namespace Gaudi {

  IAppMgrUI*   createApplicationMgrEx( const std::string& dllname, const std::string& factname );
  IAppMgrUI*   createApplicationMgr( const std::string& dllname, const std::string& factname );
  IAppMgrUI*   createApplicationMgr( const std::string& dllname );
  IAppMgrUI*   createApplicationMgr();
  IInterface*  createInstance( const std::string& name, const std::string& factname, const std::string& ddlname );
  ISvcLocator* svcLocator();
  /** Set new instance of service locator.
      @param    newInstance  Current instance of service locator.
      @return   Previous instance of service locator object.
  */
  ISvcLocator* setInstance( ISvcLocator* newInstance );
  /** Set new instance of service locator.
      @param    newInstance  Current instance of service locator.
      @return   Previous instance of service locator object.
  */
  IAppMgrUI* setInstance( IAppMgrUI* newInstance );
} // namespace Gaudi
