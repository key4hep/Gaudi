// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE test_StringKey
#include <boost/test/unit_test.hpp>

#include <GaudiKernel/IAlgTool.h>
#include <GaudiKernel/IService.h>
#include <GaudiKernel/ServiceHandle.h>
#include <GaudiKernel/ToolHandle.h>

#include <string>

BOOST_AUTO_TEST_CASE( TestToolHandle ) {
  {
    ToolHandle<IAlgTool> h( "Type/Name" );
    BOOST_TEST( h.parentName() == "ToolSvc" );
    BOOST_TEST( h.typeAndName() == "Type/Name" );

    h = "OtherType/OtherName";
    BOOST_TEST( h.type() == "OtherType" );
    BOOST_TEST( h.name() == "OtherName" );

    std::string nameType;
    h = nameType;
    BOOST_TEST( h.empty() );
  }
}

BOOST_AUTO_TEST_CASE( TestServiceHandle ) {
  {
    ServiceHandle<IService> h( "Type/Name", "Parent" );
    BOOST_TEST( h.parentName() == "Parent" );
    BOOST_TEST( h.typeAndName() == "Type/Name" );

    h = "OtherType/OtherName";
    BOOST_TEST( h.type() == "OtherType" );
    BOOST_TEST( h.name() == "OtherName" );

    std::string nameType;
    h = nameType;
    BOOST_TEST( h.empty() );
  }
}
