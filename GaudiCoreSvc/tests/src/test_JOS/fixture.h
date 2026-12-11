// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <Gaudi/PluginService.h>
#include <GaudiKernel/Bootstrap.h>
#include <GaudiKernel/IAppMgrUI.h>
#include <GaudiKernel/IProperty.h>
#include <GaudiKernel/PropertyHolder.h>
#include <GaudiKernel/SmartIF.h>
#include <string>

#ifndef NO_BOOST
#  include <boost/test/unit_test.hpp>
#else
#  define BOOST_REQUIRE( x )
#endif

struct Fixture {
  Fixture( const std::string& jos_name = "JobOptionsSvc", int outLevel = 6 ) {
    // Load required libraries (bypass PluginService)
    Gaudi::PluginService::v2::Details::Registry::instance().loadPluginLibrary( "libGaudiCoreSvc.so" );

    // == Begin Bootstrap
    // Instantiate the application
    auto app = Gaudi::createApplicationMgr();

    SmartIF<IProperty> appProp{ app };
    BOOST_REQUIRE( appProp );

    appProp->setProperty( "JobOptionsSvcType", jos_name ).ignore();
    // prevent reading of options file
    appProp->setProperty( "JobOptionsType", "NONE" ).ignore();
    // prevent printout of ApplicationMgr banner
    appProp->setPropertyRepr( "AppName", "''" ).ignore();
    appProp->setProperty( "OutputLevel", outLevel ).ignore();

    BOOST_REQUIRE( app->configure() );
    // == End Bootstrap
  }

  ~Fixture() = default;
};

/// Helper to allow instantiation of PropertyHolder.
struct TestPropertyHolder : public PropertyHolder<implements<IProperty, INamedInterface>> {
  const std::string& name() const override { return m_name; }
  std::string        m_name{ "test" };
};

#ifdef NO_BOOST
#  undef BOOST_REQUIRE
#endif
