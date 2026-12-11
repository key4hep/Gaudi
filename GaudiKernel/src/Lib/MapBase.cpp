// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/MapBase.h>
#include <GaudiKernel/System.h>
#include <stdexcept>

/** @file
 *  Implementation file for class Gaudi::Utils::MapBase
 *
 *  @author Vanya BELYAEV Ivan.Belyaev@itep.ru
 *  @date 2010-02-20
 */

Gaudi::Utils::MapBase::~MapBase() {}
void Gaudi::Utils::MapBase::throw_out_of_range_exception() const {
  std::string _nam = System::typeinfoName( typeid( *this ) );
  throw std::out_of_range( _nam.c_str() );
}
