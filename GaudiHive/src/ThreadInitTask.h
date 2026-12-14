// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#pragma once

// Framework includes
#include <GaudiKernel/ISvcLocator.h>
#include <GaudiKernel/IThreadInitTool.h>
#include <GaudiKernel/SmartIF.h>
#include <GaudiKernel/ToolHandle.h>

// STL includes
#include <atomic>
#include <barrier>
#include <vector>

/** @class ThreadInitTask
 *  @brief Special TBB task used by ThreadPoolSvc to wrap execution of
 *  IThreadInitTools.
 *
 *  @author Charles Leggett
 */

class ThreadInitTask {

public:
  ThreadInitTask( ToolHandleArray<IThreadInitTool>& tools, std::barrier<>* b, ISvcLocator* svcLocator,
                  bool terminate = false )
      : m_barrier( b ), m_serviceLocator( svcLocator ), m_terminate( terminate ) {
    m_tools.reserve( tools.size() );
    for ( auto& tool : tools ) { m_tools.push_back( tool.get() ); }
  }

  /** @brief Execute the task
   *
   *  Will loop over IThreadInitTools and execute each one.
   */
  void operator()() const;

  static bool execFailed() { return m_execFailed; }

private:
  std::vector<IThreadInitTool*> m_tools;

  std::barrier<>*      m_barrier = nullptr;
  SmartIF<ISvcLocator> m_serviceLocator;
  bool                 m_terminate = false;

  static std::atomic<bool> m_execFailed;
};
