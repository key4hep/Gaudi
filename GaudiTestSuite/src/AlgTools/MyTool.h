// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Include files
#include "IMyTool.h"
#include <GaudiKernel/AlgTool.h>

/** @class MyTool MyTool.h
 *  This is an interface class for a example tool
 *
 *  @author Pere Mato
 *  @date   14/10/2001
 */
class MyTool : public extends<AlgTool, IMyTool, IMyOtherTool> {
public:
  /// Standard Constructor
  using extends::extends;

  /// IMyTool interface
  const std::string& message() const override;
  void               doIt() const override;
  // IMyOtherTool interface
  void doItAgain() const override;

  /// Overriding initialize and finalize
  StatusCode initialize() override;
  StatusCode finalize() override;

  /// Standard destructor
  ~MyTool() override;

private:
  /// Properties
  Gaudi::Property<int>         m_int{ this, "Int", 100 };
  Gaudi::Property<double>      m_double{ this, "Double", 100. };
  Gaudi::Property<std::string> m_string{ this, "String", "hundred" };
  Gaudi::Property<bool>        m_bool{ this, "Bool", true };
};
