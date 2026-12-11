// SPDX-FileCopyrightText: 2013 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

/// @author Marco Clemencic <marco.clemencic@cern.ch>
/// See @ref GaudiPluginService-readme

#include <Gaudi/Details/PluginServiceCommon.h>

#if GAUDI_PLUGIN_SERVICE_USE_V2
#  include <Gaudi/PluginServiceV2.h>
#else
#  include <Gaudi/PluginServiceV1.h>
#endif
