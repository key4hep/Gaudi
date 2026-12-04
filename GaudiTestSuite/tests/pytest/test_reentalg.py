#####################################################################################
# (c) Copyright 2024-2026 CERN for the benefit of the LHCb and ATLAS collaborations #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                            #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################
from GaudiTesting import GaudiExeTest
from GaudiTesting.preprocessors import SortGroupOfLines, normalizeTestSuite


class TestReEntAlg(GaudiExeTest):
    command = ["gaudirun.py", "../../options/ReEntAlg.py"]
    reference = "refs/ReEntAlg.yaml"
    # The "execute()" and "... done in" lines of different slots are printed from
    # different threads, ordered only by sleeps (50 ms stagger per slot, 2000 ms +
    # 500 ms per slot of work), which leaves near-ties between slots that a loaded
    # machine can swap. Compare the block of these lines as a sorted set: each
    # event must still be executed and completed with the expected duration, and
    # the concurrency is checked by "Maximum number of concurrent executions".
    preprocessor = normalizeTestSuite + SortGroupOfLines(
        r"^ReEntAlg\s+INFO (execute\(\): context:|\.\.\. done in )"
    )
