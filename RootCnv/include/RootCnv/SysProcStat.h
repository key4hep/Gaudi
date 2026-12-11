// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
/*
 * SysProcStat.h
 *
 *  Created on: Jul 6, 2012
 *      Author: Ivan Valencik
 */

#pragma once

namespace Gaudi {
  class SysProcStat {

  public:
    int           pid, ppid, pgrp, session, tty_nr, tpgid, exit_signal, processor;
    long unsigned flags, minflt, cminflt, majflt, cmajflt, utime, stime, startime, vsize, rlim, startcode, endcode,
        startstack, kstkesp, kstkeip, signal, blocked, sigingore, sigcatch, wchan, nswap, cnswap;
    long int cutime, cstime, priority, nice, num_threads, itrealvalue, rss;
    char     comm[128], state;

    long time;

    SysProcStat();
    virtual ~SysProcStat() = default;

    // updates the values by calling /proc/self/stat
    virtual int update();
  };
} // namespace Gaudi
