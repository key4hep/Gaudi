// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

#include <Math/Vector3D.h>

/** @namespace Gaudi
 *
 *  General Gaudi namepace
 *
 *  @author Juan PALACIOS
 *  @date   2005-11-21
 */
namespace Gaudi {

  // NB : Please remember to give a simple doxygen comment for each tyedef

  typedef ROOT::Math::XYZVector        XYZVector;        ///<  Cartesian 3D vector (double)
  typedef ROOT::Math::Polar3DVector    Polar3DVector;    ///<  Polar 3D vector (double)
  typedef ROOT::Math::RhoEtaPhiVector  RhoEtaPhiVector;  ///<  RhoEtaPhi 3D vector (double)
  typedef ROOT::Math::RhoZPhiVector    RhoZPhiVector;    ///<  RhoZPhi 3D vector (double)
  typedef ROOT::Math::XYZVectorF       XYZVectorF;       ///<  Cartesian 3D vector (float)
  typedef ROOT::Math::Polar3DVectorF   Polar3DVectorF;   ///<  Polar 3D vector (float)
  typedef ROOT::Math::RhoEtaPhiVectorF RhoEtaPhiVectorF; ///<  RhoEtaPhi 3D vector (float)
  typedef ROOT::Math::RhoZPhiVectorF   RhoZPhiVectorF;   ///<  RhoZPhi 3D vector (float)
} // namespace Gaudi
