// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/IAlgTool.h>
#include <GaudiKernel/Time.h>
#include <string>

/** @class IEventTimeDecoder IEventTimeDecoder.h GaudiKernel/IEventTimeDecoder.h
 *
 *  Interface that a Tool that decodes the event time has to implement.
 *
 *  @author Marco Clemencic
 *  @date   2006-09-21
 */
class IEventTimeDecoder : virtual public IAlgTool {
public:
  /// InterfaceID
  DeclareInterfaceID( IEventTimeDecoder, 2, 0 );

  /// Return the time of current event.
  virtual Gaudi::Time getTime() const = 0;
};
