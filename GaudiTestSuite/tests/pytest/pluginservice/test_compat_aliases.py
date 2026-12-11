# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestCompatAliases(GaudiExeTest):
    command = ["../../scripts/test_compat_aliases.py"]

    @classmethod
    def update_env(cls, env):
        env["LD_LIBRARY_PATH"] = cls.expand_vars_from(
            "$ENV_PROJECT_BINARY_DIR/GaudiPluginService:$ENV_PROJECT_BINARY_DIR/Gaudi/GaudiPluginService:$LD_LIBRARY_PATH",
            env,
        )
