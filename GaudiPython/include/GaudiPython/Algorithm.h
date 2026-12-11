// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once
// ============================================================================
// Include Files
// ============================================================================
// Python
// ============================================================================
#include <Python.h>
// ============================================================================
// GaudiKernel
// ============================================================================
#include <GaudiKernel/Algorithm.h>
#include <GaudiKernel/Bootstrap.h>
// ============================================================================
// GaudiPython
// ============================================================================
#include <GaudiPython/GaudiPython.h>
// ============================================================================

namespace GaudiPython {
  /// call the python method
  StatusCode call_python_method( PyObject* self, const char* method );
} // namespace GaudiPython

namespace GaudiPython {

  /** @class PyAlgorithm
   *  Python Algorithm base class
   */
  class PyAlgorithm : public Algorithm {
  public:
    /** constructor
     *  @param self python objects
     *  @param name name of algorithm instance
     */
    PyAlgorithm( PyObject* self, const std::string& name );

  public:
    StatusCode  initialize() override;
    StatusCode  start() override;
    StatusCode  execute() override;
    StatusCode  stop() override;
    StatusCode  finalize() override;
    IAlgorithm* myself() { return this; }

  private:
    PyObject* m_self;
  };
  // ==========================================================================
} //                                               end of namespace GaudiPython
// ============================================================================
// The END
// ============================================================================
