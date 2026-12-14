// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Framework includes
#include <GaudiKernel/AppReturnCode.h>
#include <GaudiKernel/IProperty.h>
#include <GaudiKernel/SmartIF.h>

/// Helper class to set the application return code in case of early exit
/// (e.g. exception).
class RetCodeGuard {
public:
  inline RetCodeGuard( const SmartIF<IProperty>& appmgr, int retcode ) : m_appmgr( appmgr ), m_retcode( retcode ) {}
  inline void ignore() { m_retcode = Gaudi::ReturnCode::Success; }
  inline ~RetCodeGuard() {
    if ( Gaudi::ReturnCode::Success != m_retcode ) { Gaudi::setAppReturnCode( m_appmgr, m_retcode ).ignore(); }
  }

private:
  SmartIF<IProperty> m_appmgr;
  int                m_retcode;
};
