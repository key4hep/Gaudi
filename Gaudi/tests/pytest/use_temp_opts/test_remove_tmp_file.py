#!/usr/bin/env python3
# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import os

from conftest import OptParseTest


class Test(OptParseTest):
    @classmethod
    def update_env(cls, env):
        # The environment variable GAUDI_TEMP_OPTS_FILE is used
        # internally by gaudirun.py --use-temp-opts
        tmp_opts = os.path.join(cls.popen_kwargs["cwd"] / "tmp.opts")
        with open(tmp_opts, "w") as f:
            f.write("MyAlg.MyOpt = 1;\n")
        env["GAUDI_TEMP_OPTS_FILE"] = tmp_opts
        env["GAUDIAPPNAME"] = ""
        env["GAUDIAPPVERSION"] = ""

    options = None  # options are taken from $GAUDI_TEMP_OPTS_FILE

    expected_dump = {"MyAlg": {"MyOpt": 1}}

    def test_tmp_file_removed(self):
        assert not os.path.exists(self.cwd / "tmp.opts")
