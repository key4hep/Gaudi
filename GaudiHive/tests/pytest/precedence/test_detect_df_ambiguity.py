# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class Test(GaudiExeTest):
    command = ["gaudirun.py", "-v", "../../../options/ModelDFAmbiguity.py"]
    timeout = 120
    returncode = 1

    test_signature = GaudiExeTest.find_reference_block(
        """
        PrecedenceSvc        ERROR   Conditional (C) and/or unconditional (U) topology violations found in the DF realm:

         (U): '/Event/A' <---- | UpdaterAlg2 (U) | UpdaterAlg4 (U) | ProducerAlg1 (C) | UpdaterAlg1 (C) |
         (C): '/Event/B' <---- | ProducerAlg2 (C) | UpdaterAlg3 (C) |
        """
    )
