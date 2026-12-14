// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

class IInspector;
class IInspectable;

/** @class IInspectable IInspectable.h GaudiKernel/IInspectable.h

    Interface definition of an inspectable object.
    The IInspectable interface must be implemented by all objects that are to be inspected

*/
class IInspectable {
public:
  virtual ~IInspectable() = default;

  /** return FALSE if doesn't accept Inspecetor so that diagnostic
message can be printed. Calls the inspect member function of
the Inspector on all the members it wants to inspect.
*/
  virtual bool acceptInspector( IInspector* pI ) = 0;
  /** return FALSE if doesn't accept Inspecetor so that diagnostic
message can be printed. Calls the inspect member function of
the Inspector on all the members it wants to inspect.
*/
  virtual bool acceptInspector( IInspector* pI ) const = 0;
};
