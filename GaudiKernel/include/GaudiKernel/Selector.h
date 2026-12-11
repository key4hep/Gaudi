// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/SelectStatement.h>

namespace NTuple {
  class Tuple;
}

namespace NTuple {
  /** NTuple Selector class.
   */
  class Selector : public SelectStatement {
  protected:
    /// reference to parent interface
    IInterface* m_parent;
    /// Boolean to indicate need for initialization
    bool m_firstCall;
    /// StatusCode indication initialization result
    StatusCode m_status;

  public:
    /// Standard constructor
    Selector( IInterface* svc ) : m_parent( svc ), m_firstCall( true ) {}
    /// Standard Destructor
    virtual ~Selector() = default;
    /// Check for first call
    bool firstCall() const { return m_firstCall; }
    /// Access initialization status
    StatusCode initResult() const { return m_status; }
    /// Default callback from interface
    bool operator()( void* nt ) override;
    /// Specialized callback for NTuples
    virtual bool operator()( NTuple::Tuple* nt );
    /// Selector Initialization
    virtual StatusCode initialize( NTuple::Tuple* nt );
  };
} // namespace NTuple
