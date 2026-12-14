// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <GaudiKernel/DataObject.h>

#include <GaudiKernel/StreamBuffer.h>

namespace Gaudi {
  namespace TestSuite {

    // CLID definition
    static const CLID& CLID_Collision = 1111;

    /** @class Collision
     */

    class Collision : public DataObject {
    public:
      /// Constructors
      Collision() = default;
      Collision( int num ) : DataObject(), m_collision( num ) {}

      /// Retrieve reference to class definition structure
      const CLID&        clID() const override { return classID(); }
      static const CLID& classID() { return CLID_Collision; }

      void setCollision( int num ) { m_collision = num; }
      int  collision() const { return m_collision; }
      //  std::vector<double, CLHEP::HepGenMatrix::Alloc<double,25> >& matrix() {
      //    return m_matrix;
      //  }
      /// Serialize the object for writing
      StreamBuffer& serialize( StreamBuffer& s ) const;
      /// Serialize the object for reading
      StreamBuffer& serialize( StreamBuffer& s );

    private:
      /// Collision number
      int m_collision{ 0 };
      //  std::vector<double, CLHEP::HepGenMatrix::Alloc<double,25> >           m_matrix;
    };

    /// Serialize the object for writing
    inline StreamBuffer& Collision::serialize( StreamBuffer& s ) const { return s << m_collision; }

    /// Serialize the object for reading
    inline StreamBuffer& Collision::serialize( StreamBuffer& s ) { return s >> m_collision; }
  } // namespace TestSuite
} // namespace Gaudi
