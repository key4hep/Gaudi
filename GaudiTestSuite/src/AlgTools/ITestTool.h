// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Include files
// from STL
#include <string>

// from Gaudi
#include <GaudiKernel/IAlgTool.h>

/** @class ITestTool ITestTool.h
 *
 *
 *  @author Chris Jones
 *  @date   2004-03-08
 */

class ITestTool : public virtual IAlgTool {

public:
  /// InterfaceID
  DeclareInterfaceID( ITestTool, 2, 0 );
  virtual ~ITestTool() {}

protected:
private:
};
