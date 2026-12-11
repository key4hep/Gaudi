// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/AlgTool.h>
#include <GaudiKernel/DataObjectHandle.h>

namespace Gaudi {
  namespace TestSuite {

    struct FloatTool : public AlgTool {

      FloatTool( const std::string& type, const std::string& name, const IInterface* parent )
          : AlgTool( type, name, parent ) {}

      float getFloat() const;

      DataObjectReadHandle<float> m_float{ this, "Input", "/Event/MyFloat" };
    };
  } // namespace TestSuite
} // namespace Gaudi
