// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
///////////////////////////////////////////////////////////////////
// RootFileHandler.h
// Provides open/close/reopen functions for ROOT files
//
// Author: C.Leggett
///////////////////////////////////////////////////////////////////

#pragma once

#include <GaudiKernel/IFileMgr.h>
#include <GaudiKernel/IMessageSvc.h>
#include <GaudiKernel/MsgStream.h>

#include <string>

class RootFileHandler {

public:
  RootFileHandler( IMessageSvc* );

  Io::open_t openRootFile( const std::string& n, const Io::IoFlags& f, const std::string& desc, Io::Fd& fd,
                           void*& ptr );

  Io::close_t  closeRootFile( void* ptr );
  Io::reopen_t reopenRootFile( void*, const Io::IoFlags& );

private:
  MsgStream m_log;
  int       m_level;
};
