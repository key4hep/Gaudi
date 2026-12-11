# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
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
