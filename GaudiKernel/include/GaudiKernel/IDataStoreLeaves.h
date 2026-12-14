// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/IAlgTool.h>
#include <vector>

class DataObject;

/** Interface for a tool or service that returns a list of leaves (paths) in a
 *  transient store.
 *
 *  @author Marco Clemencic
 */
class IDataStoreLeaves : virtual public IAlgTool {

public:
  /// InterfaceID
  DeclareInterfaceID( IDataStoreLeaves, 1, 0 );

  /// Returned type
  typedef std::vector<DataObject*> LeavesList;

  /// Return the list of leaves.
  virtual const LeavesList& leaves() const = 0;
};
