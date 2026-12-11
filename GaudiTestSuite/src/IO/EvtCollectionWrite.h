// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
//      ====================================================================
//  EvtCollection.Write.h
//      --------------------------------------------------------------------
//
//      Package   : GaudiTestSuite/EvtCollection
//
//      Author    : Markus Frank
//
//      ====================================================================
#pragma once

// Framework include files
#include <GaudiKernel/Algorithm.h> // Required for inheritance
#include <GaudiKernel/NTuple.h>
#include <GaudiKernel/ServiceHandle.h>

// Forward declarations
class INtupleSvc;

namespace Gaudi {
  namespace TestSuite {
    class MyTrack;
  }
} // namespace Gaudi
/** User example objects: EvtCollectionWrite

    Description:
    A small class creating an event collection.

    Author:  M.Frank
    Version: 1.0
*/
class EvtCollectionWrite : public Algorithm {

  Gaudi::Property<int> m_nMCcut{ this, "NumMcTracks", 50, "" };

  NTuple::Item<int>                        m_ntrkColl;
  NTuple::Item<float>                      m_eneColl;
  NTuple::Item<Gaudi::TestSuite::MyTrack*> m_trackItem;
  NTuple::Array<float>                     m_trkMom;
  NTuple::Array<float>                     m_trkMomFixed;
  NTuple::Item<IOpaqueAddress*>            m_evtAddrColl;
  NTuple::Item<IOpaqueAddress*>            m_evtAddrCollEx;
  ServiceHandle<INTupleSvc>                m_evtTupleSvc{ this, "NTupleSvc", "EvtTupleSvc" };

public:
  /// Constructor: A constructor of this form must be provided.
  using Algorithm::Algorithm;
  /// Initialize
  StatusCode initialize() override;
  /// Finalize
  StatusCode finalize() override { return StatusCode::SUCCESS; }
  /// Event callback
  StatusCode execute() override;
};
