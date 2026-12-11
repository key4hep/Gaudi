// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/ClassID.h>

/** @class IClassInfo IClassInfo.h GaudiKernel/IClassInfo.h

    Data base class allowing to store persistent type information
*/
class IClassInfo {
public:
  /// Standard Destructor
  virtual ~IClassInfo() = default;
  /// Retrieve Pointer to class definition structure
  virtual const CLID& clID() const = 0;
};
