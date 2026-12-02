/***********************************************************************************\
* (c) Copyright 1998-2026 CERN for the benefit of the LHCb and ATLAS collaborations *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
#include <Gaudi/Functional/Consumer.h>
#include <Gaudi/Functional/Producer.h>
#include <GaudiKernel/AnyDataWrapper.h>
#include <string>
#include <vector>
//-----------------------------------------------------------------------------
// Implementation file for class : AnyData{Get,Put}Algorithm
//
// 2016-05-26 : Roel Aaij
//-----------------------------------------------------------------------------

/** @class AnyDataPutAlgorithm AnyDataPutAlgorithm.h AnyData/AnyDataPutAlgorithm.h
 *
 *  @author Roel Aaij
 *  @date   2016-05-26
 */
class AnyDataPutAlgorithm : public Gaudi::Functional::Producer<std::tuple<int, std::vector<int>, std::vector<int>>()> {
public:
  AnyDataPutAlgorithm( const std::string& name, ISvcLocator* svcLoc )
      : Producer( name, svcLoc,
                  { KeyValue{ "IntOutput", "TestAnyData/One" }, KeyValue{ "VecOutput", "TestAnyData/Two" },
                    KeyValue{ "IdsOutput", "/Event/Test/Ids" } } ) {}

  std::tuple<int, std::vector<int>, std::vector<int>> operator()() const override {
    return { 0, { 0, 1, 2, 3 }, { 42, 84 } };
  }
};

DECLARE_COMPONENT( AnyDataPutAlgorithm )

/** @class AnyDataGetAlgorithm AnyDataGetAlgorithm.h AnyData/AnyDataGetAlgorithm.h
 *
 *  @author Roel Aaij
 *  @date   2016-05-26
 */
template <class T>
class AnyDataGetAlgorithm
    : public Gaudi::Functional::Consumer<void( const AnyDataWrapperBase&, const std::vector<int>& )> {
public:
  AnyDataGetAlgorithm( const std::string& name, ISvcLocator* svcLoc )
      : Consumer( name, svcLoc, { KeyValue{ "Location", "" }, KeyValue{ "Input", "/Event/Test/Ids" } } ) {}

  void operator()( const AnyDataWrapperBase& base, const std::vector<int>& ids ) const override {
    info() << "Got base from " << inputLocation<0>() << endmsg;

    const auto* i = dynamic_cast<const AnyDataWrapper<T>*>( &base );
    if ( i ) {
      info() << "Got " << System::typeinfoName( typeid( T ) ) << " from " << inputLocation<0>() << ": " << i->getData()
             << endmsg;
    }

    info() << "AnyDataHandler holds:";
    for ( const auto& id : ids ) info() << id << " ";
    info() << endmsg;
  }
};

DECLARE_COMPONENT_WITH_ID( AnyDataGetAlgorithm<int>, "AnyDataGetAlgorithm_Int" )
DECLARE_COMPONENT_WITH_ID( AnyDataGetAlgorithm<std::vector<int>>, "AnyDataGetAlgorithm_VectorInt" )
