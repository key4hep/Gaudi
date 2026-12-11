// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/IAlgTool.h>
#include <GaudiKernel/TypeNameString.h>
#include <string>

/** Interface of tools used by the DataOnDemandSvc to choose the type of node to
 * be created at a path.
 *
 * @author Marco Clemencic
 * @date 13/01/2012
 */
class IDODNodeMapper : virtual public IAlgTool {
public:
  /// InterfaceID
  DeclareInterfaceID( IDODNodeMapper, 1, 0 );

  /// For the given path, returns a the type name of the object to be created at
  /// the path.
  virtual std::string nodeTypeForPath( const std::string& path ) = 0;
};
