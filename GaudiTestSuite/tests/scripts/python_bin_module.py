#!/usr/bin/env python3
# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0

import sys
import unittest


class TestCase(unittest.TestCase):
    def setUp(self):
        unittest.TestCase.setUp(self)

    def tearDown(self):
        unittest.TestCase.tearDown(self)

    def test_000_Import(self):
        try:
            import GaudiTestSuite.PyExample  # noqa: F401
        except ImportError:
            self.fail(f"Cannot import GaudiTestSuite.PyExample from {sys.path}")

    def test_010_Function(self):
        import GaudiTestSuite.PyExample

        self.assertEqual(GaudiTestSuite.PyExample.greet(), "hello, world")


if __name__ == "__main__":
    unittest.main(testRunner=unittest.TextTestRunner(stream=sys.stdout, verbosity=2))
