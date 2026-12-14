// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Framework include files
#include <GaudiKernel/Algorithm.h>         // Required for inheritance
#include <GaudiKernel/IIncidentListener.h> // Required for inheritance

// Forward declarations
#include <mutex>

class IIncidentSvc;

/** @class ReadAlg ReadAlg.h

    ReadAlg class for the RootIOExample

    @author Markus Frank
*/

class ReadAlg : public Algorithm, virtual public IIncidentListener {
  /// Reference to run records data service
  SmartIF<IDataProviderSvc> m_recordSvc;
  /// Reference to incident service
  SmartIF<IIncidentSvc>        m_incidentSvc;
  Gaudi::Property<std::string> m_incidentName{ this, "IncidentName", "", "incident name of records service" };
  /// protection for thread safe usage
  std::mutex m_mutex;

public:
  /// Constructor: A constructor of this form must be provided.
  using Algorithm::Algorithm;
  /// Initialize
  StatusCode initialize() override;
  /// Finalize
  StatusCode finalize() override;
  /// Event callback
  StatusCode execute() override;
  /// IIncidentListener override: Inform that a new incident has occured
  void handle( const Incident& incident ) override;
};
