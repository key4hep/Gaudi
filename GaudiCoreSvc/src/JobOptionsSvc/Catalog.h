// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "Property.h"
#include "PropertyName.h"
#include "PropertyValue.h"
#include <boost/ptr_container/ptr_set.hpp>
#include <iostream>
#include <map>
#include <string>
#include <vector>
namespace Gaudi {
  namespace Parsers {
    class Catalog final {
    public:
      using PropertySet = boost::ptr_set<Property, Property::LessThen>;
      using CatalogSet  = std::map<std::string, PropertySet, std::less<>>;

      using value_type     = CatalogSet::value_type;
      using iterator       = CatalogSet::iterator;
      using const_iterator = CatalogSet::const_iterator;

      iterator       begin() { return catalog_.begin(); }
      const_iterator begin() const { return catalog_.begin(); }
      iterator       end() { return catalog_.end(); }
      const_iterator end() const { return catalog_.end(); }

      std::vector<std::string> ClientNames() const;
      bool                     Add( Property* property );
      template <typename Value>
      bool        Add( std::string client, std::string property, const Value& value );
      Property*   Find( std::string_view client, std::string_view name );
      std::string ToString() const;
      /// print the content of the catalogue to std::ostream
      std::ostream& fillStream( std::ostream& out ) const;

    private:
      CatalogSet catalog_;
    };
    /// printout operator
    inline std::ostream& operator<<( std::ostream& o, const Catalog& c ) { return c.fillStream( o ); }
  } // namespace Parsers
} // namespace Gaudi

template <typename Value>
inline bool Gaudi::Parsers::Catalog::Add( std::string client, std::string property, const Value& value ) {
  return Add( new Property( PropertyName( std::move( client ), std::move( property ) ), PropertyValue( value ) ) );
}
