// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/DataObject.h>
#include <iostream>

namespace Gaudi {
  namespace TestSuite {

    class Collision;

    // CLID definition
    static const CLID& CLID_Counter = 1109;

    /** @class Counter
        Simple counter object

        @author Markus Frank
    */

    class Counter : public DataObject {

    public:
      /// Constructors
      Counter();

      /// Retrieve reference to class definition structure
      const CLID&        clID() const override { return classID(); }
      static const CLID& classID() { return CLID_Counter; }

      /// Retrieve counter value
      int value() const { return m_counter; }
      /// Increment counter
      int increment() { return ++m_counter; }
      /// Decrement counter
      int decrement() { return --m_counter; }
      /// Set value
      void set( int val ) { m_counter = val; }

    private:
      /// Counter number
      int m_counter;
    };
  } // namespace TestSuite
} // namespace Gaudi
