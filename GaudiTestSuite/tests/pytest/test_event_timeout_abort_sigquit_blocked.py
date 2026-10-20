#####################################################################################
# (c) Copyright 2026 CERN for the benefit of the LHCb and ATLAS collaborations      #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                            #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################
import signal

import pytest
from GaudiTesting import GaudiExeTest, platform_matches


def config():
    """
    Run an event that takes longer than the EventWatchdogAlg timeout,
    with AbortOnTimeout enabled.

    See https://gitlab.cern.ch/gaudi/Gaudi/-/work_items/428
    """
    from GaudiConfig2 import Configurables as C

    app = C.ApplicationMgr(
        EvtMax=1,
        EvtSel="NONE",
        TopAlg=[
            C.Gaudi.EventWatchdogAlg(
                EventTimeout=2, StackTrace=False, AbortOnTimeout=True
            ),
            C.GaudiTesting.SleepyAlg("Sleepy", SleepTime=10),
        ],
    )
    return [app] + list(app.TopAlg)


def block_signals():
    signal.pthread_sigmask(signal.SIG_BLOCK, {signal.SIGQUIT, signal.SIGABRT})


@pytest.mark.skipif(
    platform_matches(["asan", "lsan", "ubsan", "tsan"]),
    reason="Unsupported platform",
)
class Test(GaudiExeTest):
    """
    The watchdog must abort the process even if SIGQUIT and SIGABRT are
    blocked in the signal mask inherited from the parent process.
    """

    command = ["gaudirun.py", f"{__file__}:config"]
    popen_kwargs = {"preexec_fn": block_signals}
    returncode = -6

    def test_stdout(self, stdout):
        assert (
            stdout.count(
                b"FATAL too much time on a single event (s: 0  e: 0): aborting process"
            )
            == 1
        )
