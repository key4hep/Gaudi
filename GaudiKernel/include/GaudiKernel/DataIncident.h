// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/Incident.h>

/**
 * @class DataIncident DataIncident.h GaudiKernel/DataIncident.h
 *
 * Data service incident class.
 *
 * @author   Markus Frank
 * @version  1.0
 */
template <class T>
class ContextIncident : public Incident {
  T m_tag;

public:
  /// Initializing Constructor
  /** @param source   [IN]  Incident source (service or algorithm name)
   * @param type     [IN]  Incident type
   * @param tag      [IN]  Incident tag
   *
   * @return Reference to ContextIncident object.
   */
  ContextIncident( std::string src, std::string typ, T tag )
      : Incident( std::move( src ), std::move( typ ) ), m_tag( std::move( tag ) ) {}

  /// Accesssor to the tag value (CONST)
  const T& tag() const { return m_tag; }
};

/// Specific incident type used by the data-on-demand-service
typedef ContextIncident<std::string> DataIncident;
