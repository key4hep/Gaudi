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

// This file exists solely to give WriteHandleAlg.h a translation unit. WriteHandleAlg is
// defined entirely in its header, which also contains the DECLARE_COMPONENT macro that
// registers the factory with the Gaudi plugin service. Without a .cpp that #includes the
// header, DECLARE_COMPONENT never fires

#include "WriteHandleAlg.h"
