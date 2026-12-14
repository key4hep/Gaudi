// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#define _ImplementContainerDictionaryFactory( x )
#define _ImplementDataObjectDictionaryFactory( x )
#define _ImplementDictionaryFactory( x )
#define DLL_DECL_CONTAINERDICT( x )
#define DLL_DECL_OBJECTDICT( x )

#include <GaudiKernel/ObjectFactory.h>
#include <GaudiKernel/ObjectList.h>
#include <GaudiKernel/ObjectVector.h>

#define _ImplementContainedFactories( x )                                                                              \
  _ImplementContainerDictionaryFactory( x ) _ImplementContainedObjectFactory( x )                                      \
      _ImplementDataObjectFactory( x##Vector ) _ImplementDataObjectFactory( x##List )

#define DLL_DECL_CONTAINEDOBJECTFACTORIES( x )                                                                         \
  DLL_DECL_CONTAINERDICT( x )                                                                                          \
  DLL_DECL_OBJECTFACTORY( x )                                                                                          \
  DLL_DECL_OBJECTFACTORY( x##Vector )                                                                                  \
  DLL_DECL_OBJECTFACTORY( x##List )
