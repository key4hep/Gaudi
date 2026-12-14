# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest
from GaudiTesting.preprocessors import RegexpReplacer, normalizeTestSuite


class TestAll2(GaudiExeTest):
    command = ["gaudirun.py", "../../../options/Properties.opts"]
    reference = "../refs/Properties2.yaml"

    @classmethod
    def update_env(cls, env):
        env["JOBOPTSEARCHPATH"] = cls.expand_vars_from(
            "$ENV_PROJECT_SOURCE_DIR/GaudiTestSuite/options:$ENV_PROJECT_SOURCE_DIR/Gaudi/GaudiTestSuite/options",
            env,
        )
        cls.unset_vars(env, ["GAUDIAPPNAME", "GAUDIAPPVERSION"])

    preprocessor = normalizeTestSuite + RegexpReplacer(
        r"(JobOptionsSvc\.(SEARCH)?PATH|ApplicationMgr\.JobOptionsPath): '.*'",
        r"\1: '...'",
    )
