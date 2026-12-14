// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/DataObjectHandle.h>

template <typename T>
using AnyDataHandle [[deprecated( "please just use DataObjectHandle" )]] = DataObjectHandle<AnyDataWrapper<T>>;
