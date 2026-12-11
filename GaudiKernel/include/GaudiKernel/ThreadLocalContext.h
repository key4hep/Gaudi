// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <cstddef>

class EventContext;

namespace Gaudi {
  namespace Hive {
    /// Internal type used for the ContextId.
    typedef std::size_t ContextIdType;

    /// Return the current context id.
    /// The returned id is valid only within the (sys)Execute method of
    /// algorithms.
    ContextIdType       currentContextId();
    ContextIdType       currentContextEvt();
    const EventContext& currentContext();

    /// Used by the framework to change the value of the current context id.
    void setCurrentContextId( ContextIdType newId );
    void setCurrentContextEvt( long int evtN );
    void setCurrentContextId( ContextIdType newId, long int evtN );
    void setCurrentContextId( const EventContext* ctx );
    void setCurrentContext( const EventContext* ctx );
    void setCurrentContext( const EventContext& ctx );
  } // namespace Hive
} // namespace Gaudi
