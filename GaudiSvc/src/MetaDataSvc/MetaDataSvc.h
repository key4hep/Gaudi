// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
/*
 * MetaDataSvc.h
 *
 *  Created on: Mar 24, 2015
 *      Author: Ana Trisovic
 */

#pragma once

#include <GaudiKernel/IMetaDataSvc.h>
#include <GaudiKernel/Service.h>

namespace Gaudi {
  class MetaDataSvc : public extends<Service, IMetaDataSvc> {
  public:
    using extends::extends;

    StatusCode start() override;

    bool isEnabled() const { return m_isEnabled; }

    StatusCode collectData();

    std::map<std::string, std::string> getMetaDataMap() const override;

  private:
    Gaudi::Property<bool> m_isEnabled{ this, "Enabled", true };

    std::map<std::string, std::string> m_metadata;
  };
} // namespace Gaudi
