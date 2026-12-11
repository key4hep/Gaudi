// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/IAlgTool.h>
#include <GaudiKernel/TypeNameString.h>
#include <string>

/** Interface of tools used by the DataOnDemandSvc to choose the algorithm to be
 * run to produce the data at a path.
 *
 * @author Marco Clemencic
 * @date 13/01/2012
 */
class IDODAlgMapper : virtual public IAlgTool {
public:
  /// InterfaceID
  DeclareInterfaceID( IDODAlgMapper, 1, 0 );

  /// For the given path, returns a TypeNameString object identifying the algorithm
  /// to be run to produce the entry at the path.
  virtual Gaudi::Utils::TypeNameString algorithmForPath( const std::string& path ) = 0;
};
