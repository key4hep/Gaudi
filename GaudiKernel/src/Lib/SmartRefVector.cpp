// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/SmartRefVector.h>
#include <Python.h>
#include <ROOT/RVersion.hxx>

void SmartRefVectorImpl::SmartRefVectorPythonizer::__cppyy_pythonize__( PyObject* klass, const std::string& name ) {
  if ( name.substr( 0, 15 ) == "SmartRefVector<" ) {
    PyObject_DelAttrString( klass, "__getitem__" );
    PyObject_DelAttrString( klass, "__setitem__" );
  }
}
