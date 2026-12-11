// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

//<<<<<< INCLUDES                                                       >>>>>>
#include <GaudiKernel/Algorithm.h>
//<<<<<< CLASS DECLARATIONS                                             >>>>>>
/** @class FileMgrTest
 * @brief  an algorithm to test the FileMgr
 */

#include <GaudiKernel/IFileMgr.h>
#include <GaudiKernel/ServiceHandle.h>
#include <stdio.h>
#include <string>

class IFileMgr;
class TFile;

class FileMgrTest : public Algorithm {

public:
  FileMgrTest( const std::string& name, ISvcLocator* pSvcLocator );
  StatusCode initialize() override;
  StatusCode execute() override;
  StatusCode finalize() override;

private:
  Io::Fd      fd_1{ -1 }, fd_2{ -1 }, fd_3{ -1 }, fd_4{ -1 };
  FILE *      fp_1{ nullptr }, *fp_2{ nullptr }, *fp_3{ nullptr }, *fp_4{ nullptr };
  TFile *     fp_r1{ nullptr }, *fp_r2{ nullptr }, *fp_r3{ nullptr };
  std::string m_f1, m_f2, m_f3, m_f4, m_fr1, m_fr2, m_fr3;

  ServiceHandle<IFileMgr> p_fileMgr{ this, "FileMgr", "FileMGr" };

  StatusCode PosixOpenAction( FILEMGR_CALLBACK_ARGS );
  StatusCode allCloseAction( FILEMGR_CALLBACK_ARGS );
};
