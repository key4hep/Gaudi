// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <Gaudi/Property.h>
#include <GaudiKernel/StatusCode.h>

#include <iostream>

namespace Gaudi {
  class DataHandle;
  class DataHandleVectorBase;
} // namespace Gaudi

//---------------------------------------------------------------------------

/** DataHandleProperty.h GaudiKernel/DataHandleProperty.h
 *
 * Helper class to manage DataHandles and DataHandleColls as properties
 *
 * @author Charles Leggett
 * @date   2015-09-01
 */

//---------------------------------------------------------------------------

class DataHandleVectorProperty : public PropertyWithHandlers<> {
public:
  DataHandleVectorProperty( const std::string& name, Gaudi::DataHandleVectorBase& ref );
  DataHandleVectorProperty& operator=( const Gaudi::DataHandleVectorBase& value );

  DataHandleVectorProperty*          clone() const override;
  bool                               load( Gaudi::Details::PropertyBase& destination ) const override;
  bool                               assign( const Gaudi::Details::PropertyBase& source ) override;
  std::string                        toString() const override;
  void                               toStream( std::ostream& out ) const override;
  StatusCode                         fromString( const std::string& s ) override;
  const Gaudi::DataHandleVectorBase& value() const;
  bool                               setValue( const Gaudi::DataHandleVectorBase& value );

protected:
  /** Pointer to the real property. Reference would be better,
   *  but Reflex does not support references yet
   */
  Gaudi::DataHandleVectorBase* m_pValue = nullptr;
};

class DataHandleProperty : public PropertyWithHandlers<> {
public:
  DataHandleProperty( const std::string& name, Gaudi::DataHandle& ref );
  DataHandleProperty& operator=( const Gaudi::DataHandle& value );

  DataHandleProperty*      clone() const override;
  bool                     load( Gaudi::Details::PropertyBase& destination ) const override;
  bool                     assign( const Gaudi::Details::PropertyBase& source ) override;
  std::string              toString() const override;
  void                     toStream( std::ostream& out ) const override;
  StatusCode               fromString( const std::string& s ) override;
  const Gaudi::DataHandle& value() const;
  bool                     setValue( const Gaudi::DataHandle& value );

protected:
  /** Pointer to the real property. Reference would be better,
   *  but Reflex does not support references yet
   */
  Gaudi::DataHandle* m_pValue = nullptr;
};
