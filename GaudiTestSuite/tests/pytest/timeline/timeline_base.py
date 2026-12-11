# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import yaml
from GaudiTesting.preprocessors import RegexpReplacer, normalizeTestSuite


class TimelineBase:
    def replacer(inp):
        # since time and time difference will be different each time we test
        # let's at least check that the numbers we expect to get are all non zero
        def zeroIsErr(x):
            return "-" if int(x) > 0 else "err"

        return (
            zeroIsErr(inp.group(1))
            + " "
            + zeroIsErr(inp.group(2))
            + " "
            + inp.group(3)
            + " "
            + zeroIsErr(inp.group(4))
        )

    preprocessor = normalizeTestSuite + RegexpReplacer(
        r"^([0-9]+) ([0-9]+) ([^ ]+) ([0-9]+)", replacer
    )

    def test_stdout(self, monkeypatch):
        monkeypatch.chdir(self.cwd)
        with open(self.resolve_path(self.reference)) as ref_file:
            data = yaml.safe_load(ref_file)
        assert self.preprocessor(open(self.result_file).read()) == self.preprocessor(
            data["stdout"]
        )
