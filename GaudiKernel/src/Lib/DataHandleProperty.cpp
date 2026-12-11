// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/DataHandleProperty.h>

#include <Gaudi/Parsers/CommonParsers.h>
#include <GaudiKernel/DataHandle.h>
#include <GaudiKernel/System.h>

#include <sstream>

namespace Gaudi {
  namespace Parsers {
    StatusCode parse( DataHandle& v, std::string_view s ) {
      DataObjID id;
      auto      sc = parse( id, s );
      if ( sc ) v.setKey( std::move( id ) );
      return sc;
    }
  } // namespace Parsers

  namespace Utils {
    std::ostream& toStream( const Gaudi::DataHandle& v, std::ostream& o ) { return o << v; }
  } // namespace Utils
} // namespace Gaudi

//---------------------------------------------------------------------------

DataHandleVectorProperty::DataHandleVectorProperty( const std::string& name, Gaudi::DataHandleVectorBase& ref )
    : PropertyWithHandlers( name, typeid( Gaudi::DataHandleVectorBase ) ), m_pValue( &ref ) {}

//---------------------------------------------------------------------------

StatusCode DataHandleVectorProperty::fromString( const std::string& s ) {
  DataObjIDVector ids;
  try {
    ids = Gaudi::Details::Property::StringConverter<DataObjIDVector>{}.fromString( ids, s );
  } catch ( const std::invalid_argument& ) { return StatusCode::FAILURE; }
  m_pValue->setKeys( ids );
  return useUpdateHandler() ? StatusCode::SUCCESS : StatusCode::FAILURE;
}

//---------------------------------------------------------------------------

bool DataHandleVectorProperty::setValue( const Gaudi::DataHandleVectorBase& value ) {
  m_pValue->setKeys( value.keys() );
  return useUpdateHandler();
}

//---------------------------------------------------------------------------

std::string DataHandleVectorProperty::toString() const {
  useReadHandler();
  return Gaudi::Utils::toString( m_pValue->keys() );
}

//---------------------------------------------------------------------------
void DataHandleVectorProperty::toStream( std::ostream& out ) const {
  useReadHandler();
  Gaudi::Utils::toStream( m_pValue->keys(), out );
}

//---------------------------------------------------------------------------

DataHandleVectorProperty& DataHandleVectorProperty::operator=( const Gaudi::DataHandleVectorBase& value ) {
  setValue( value );
  return *this;
}

//---------------------------------------------------------------------------

DataHandleVectorProperty* DataHandleVectorProperty::clone() const { return new DataHandleVectorProperty( *this ); }

//---------------------------------------------------------------------------

bool DataHandleVectorProperty::load( Gaudi::Details::PropertyBase& destination ) const {
  return destination.assign( *this );
}

//---------------------------------------------------------------------------

bool DataHandleVectorProperty::assign( const Gaudi::Details::PropertyBase& source ) {
  return fromString( source.toString() ).isSuccess();
}

//---------------------------------------------------------------------------

const Gaudi::DataHandleVectorBase& DataHandleVectorProperty::value() const {
  useReadHandler();
  return *m_pValue;
}

//---------------------------------------------------------------------------

DataHandleProperty::DataHandleProperty( const std::string& name, Gaudi::DataHandle& ref )
    : PropertyWithHandlers( name, typeid( ref ) ), m_pValue( &ref ) {}

//---------------------------------------------------------------------------

StatusCode DataHandleProperty::fromString( const std::string& s ) {
  if ( !Gaudi::Parsers::parse( *m_pValue, s ).isSuccess() ) { return StatusCode::FAILURE; }
  return useUpdateHandler() ? StatusCode::SUCCESS : StatusCode::FAILURE;
}

//---------------------------------------------------------------------------

bool DataHandleProperty::setValue( const Gaudi::DataHandle& value ) {
  *m_pValue = value;
  return useUpdateHandler();
}

//---------------------------------------------------------------------------

std::string DataHandleProperty::toString() const {
  useReadHandler();
  return m_pValue->objKey();
}

//---------------------------------------------------------------------------
void DataHandleProperty::toStream( std::ostream& out ) const {
  // implicitly invokes useReadHandler()
  out << toString();
}

//---------------------------------------------------------------------------

DataHandleProperty& DataHandleProperty::operator=( const Gaudi::DataHandle& value ) {
  setValue( value );
  return *this;
}

//---------------------------------------------------------------------------

DataHandleProperty* DataHandleProperty::clone() const { return new DataHandleProperty( *this ); }

//---------------------------------------------------------------------------

bool DataHandleProperty::load( Gaudi::Details::PropertyBase& destination ) const { return destination.assign( *this ); }

//---------------------------------------------------------------------------

bool DataHandleProperty::assign( const Gaudi::Details::PropertyBase& source ) {
  return fromString( source.toString() ).isSuccess();
}

//---------------------------------------------------------------------------

const Gaudi::DataHandle& DataHandleProperty::value() const {
  useReadHandler();
  return *m_pValue;
}
