// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0

#include "createGuidAsString.h"
#include <uuid/uuid.h>

std::string Gaudi::createGuidAsString() {
  uuid_t      uuid;
  std::string uuid_s( 36, '0' );
  ::uuid_generate_time( uuid );
  ::uuid_unparse_upper( uuid, uuid_s.data() );
  return uuid_s;
}
