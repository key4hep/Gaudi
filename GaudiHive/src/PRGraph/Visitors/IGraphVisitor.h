// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

namespace concurrency {

  class DecisionNode;
  class AlgorithmNode;
  class DataNode;
  class ConditionNode;

  class IGraphVisitor {
  public:
    virtual ~IGraphVisitor() = default;

    virtual bool visitEnter( DecisionNode& ) const { return true; }
    virtual bool visit( DecisionNode& ) { return true; }

    virtual bool visitEnter( AlgorithmNode& ) const { return true; }
    virtual bool visit( AlgorithmNode& ) { return true; }

    virtual bool visitEnter( DataNode& ) const { return true; }
    virtual bool visit( DataNode& ) { return true; }

    virtual bool visitEnter( ConditionNode& ) const { return true; }
    virtual bool visit( ConditionNode& ) { return true; }

    virtual void reset() {}
  };
} // namespace concurrency
