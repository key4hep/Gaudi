// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0

// Framework includes
#include <GaudiKernel/ObjectFactory.h>

#include <GaudiCommonSvc/H1D.h>
#include <GaudiCommonSvc/H2D.h>
#include <GaudiCommonSvc/H3D.h>
#include <GaudiCommonSvc/HistogramSvc.h>
#include <GaudiCommonSvc/P1D.h>
#include <GaudiCommonSvc/P2D.h>

namespace {
  using H1D = Gaudi::Histogram1D;
  using P1D = Gaudi::Profile1D;
  using H2D = Gaudi::Histogram2D;
  using P2D = Gaudi::Profile2D;
  using H3D = Gaudi::Histogram3D;
} // namespace

DECLARE_COMPONENT( HistogramSvc )

DECLARE_DATAOBJECT_FACTORY( H1D )
DECLARE_DATAOBJECT_FACTORY( P1D )
DECLARE_DATAOBJECT_FACTORY( H2D )
DECLARE_DATAOBJECT_FACTORY( P2D )
DECLARE_DATAOBJECT_FACTORY( H3D )
