/***********************************************************************************\
* (c) Copyright 1998-2026 CERN for the benefit of the LHCb and ATLAS collaborations *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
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
