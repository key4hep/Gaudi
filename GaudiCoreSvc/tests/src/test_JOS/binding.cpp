// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE test_JOS
#include <boost/test/unit_test.hpp>

#include "fixture.h"

#include <Gaudi/Interfaces/IOptionsSvc.h>
#include <Gaudi/Property.h>
#include <GaudiKernel/ISvcLocator.h>

BOOST_AUTO_TEST_CASE( PropertyBinding ) {
  Fixture f;

  auto& jos = Gaudi::svcLocator()->getOptsSvc();

  TestPropertyHolder           ph;
  Gaudi::Property<std::string> p1{ &ph, "p1", "v1" };

  BOOST_CHECK( ph.bindPropertiesTo( jos ).isSuccess() );

  BOOST_CHECK( jos.has( "test.p1" ) );
  BOOST_CHECK_EQUAL( jos.get( "test.p1" ), "'v1'" );
}
