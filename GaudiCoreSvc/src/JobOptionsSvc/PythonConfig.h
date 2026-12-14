// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include <Gaudi/Interfaces/IOptionsSvc.h>
#include <GaudiKernel/StatusCode.h>
#include <string>

// Class to translate between Python and C++ worlds
// It will be exposed to Python via Boost (see .cpp file)
class PythonAdaptor {
public:
  PythonAdaptor( Gaudi::Interfaces::IOptionsSvc* optsSvc ) : m_optsSvc( optsSvc ) {}
  void addPropertyToJobOptions( const std::string& client, const std::string& name, const std::string& value ) {
    m_optsSvc->set( client + '.' + name, value );
  }

private:
  Gaudi::Interfaces::IOptionsSvc* m_optsSvc;
};

// Helper class to be invoked by JobOptionsSvc
class PythonConfig {
public:
  PythonConfig( Gaudi::Interfaces::IOptionsSvc* optsSvc ) : m_optsSvc( optsSvc ) {}
  StatusCode evaluateConfig( const std::string& filename, const std::string& preAction, const std::string& postAction );

private:
  Gaudi::Interfaces::IOptionsSvc* m_optsSvc;
};
