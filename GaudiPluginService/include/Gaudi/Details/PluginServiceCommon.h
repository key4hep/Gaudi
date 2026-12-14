// SPDX-FileCopyrightText: 2013 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

/// @author Marco Clemencic <marco.clemencic@cern.ch>

#ifndef GAUDI_PLUGIN_SERVICE_USE_V2
#  if defined( GAUDI_PLUGIN_SERVICE_V2 ) || !defined( GAUDI_PLUGIN_SERVICE_V1 )
#    define GAUDI_PLUGIN_SERVICE_V2_INLINE inline
#    define GAUDI_PLUGIN_SERVICE_V1_INLINE
#    define GAUDI_PLUGIN_SERVICE_USE_V2 1
#  else
#    define GAUDI_PLUGIN_SERVICE_V2_INLINE
#    define GAUDI_PLUGIN_SERVICE_V1_INLINE inline
#    define GAUDI_PLUGIN_SERVICE_USE_V2 0
#  endif
#endif
