// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/DataHandle.h>
#include <GaudiKernel/IDataHandleHolder.h>

#include <sstream>

std::string const Gaudi::DataHandle::default_type = "unknown_t";

namespace Gaudi {
  std::string DataHandle::pythonRepr() const {
    std::ostringstream ost;
    ost << "DataHandle(" << fullKey() << ", '";
    switch ( mode() ) {
    case DataHandle::Mode::Reader:
      ost << "R";
      break;
    case DataHandle::Mode::Writer:
      ost << "W";
      break;
    default:
      ost << "UNKNOWN";
      break;
    }
    ost << "', '" + default_type + "')";
    return ost.str();
  }

  std::string DataHandleVectorBase::semantics() const {
    switch ( mode() ) {
    case DataHandle::Mode::Reader:
      return "Gaudi::DataHandleVector<DataObjectReadHandle, " + type() + ">";
    case DataHandle::Mode::Writer:
      return "Gaudi::DataHandleVector<DataObjectWriteHandle, " + type() + ">";
    default:
      return "Gaudi::DataHandleVector<DataHandle, " + type() + ">";
    }
  }

  std::string DataHandleVectorBase::pythonRepr() const {
    std::ostringstream ost;
    ost << pythonPropertyClassName() << "([";
    const char* sep = "";
    for ( const auto& key : keys() ) {
      ost << sep << "'" << key.key() << "'";
      sep = ",";
    }
    ost << "], '";
    switch ( mode() ) {
    case DataHandle::Mode::Reader:
      ost << "R";
      break;
    case DataHandle::Mode::Writer:
      ost << "W";
      break;
    default:
      ost << "UNKNOWN";
      break;
    }
    ost << "', '" << type() << "')";
    return ost.str();
  }

  std::ostream& operator<<( std::ostream& str, const DataHandle& d ) {
    str << d.fullKey() << "  m: " << d.mode();
    if ( d.owner() ) str << "  o: " << d.owner()->name();
    return str;
  }
} // namespace Gaudi
