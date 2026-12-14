// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0

#include "XMLFileCatalog.h"

using namespace Gaudi;

extern "C" int testXMLFileCatalogRead( int argc, char** argv );

int main( int argc, char** argv ) { return testXMLFileCatalogRead( argc, argv ); }
