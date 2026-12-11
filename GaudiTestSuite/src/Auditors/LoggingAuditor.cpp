// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <Gaudi/Auditor.h>
#include <GaudiKernel/MsgStream.h>

/** @class LoggingAuditor
 *
 *  Simple auditor that prints the event being audited.
 *
 *  @author Marco Clemencic
 *  @date 2008-04-03
 */
namespace GaudiTestSuite {

  class LoggingAuditor : public Gaudi::Auditor {
  public:
    /// constructor
    using Auditor::Auditor;

    void before( std::string const& evt, std::string const& caller, EventContext const& ctx ) override {
      if ( ctx.valid() ) {
        info() << "Auditing before of " << evt << " for " << caller << " with context " << ctx << endmsg;
      } else {
        info() << "Auditing before of " << evt << " for " << caller << endmsg;
      }
    }

    void after( std::string const& evt, std::string const& caller, EventContext const& ctx,
                StatusCode const& ) override {
      if ( ctx.valid() ) {
        info() << "Auditing after of " << evt << " for " << caller << " with context " << ctx << endmsg;
      } else {
        info() << "Auditing after of " << evt << " for " << caller << endmsg;
      }
    }
  };

  DECLARE_COMPONENT( LoggingAuditor )
} // namespace GaudiTestSuite
