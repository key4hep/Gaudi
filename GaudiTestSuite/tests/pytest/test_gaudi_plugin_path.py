# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest


class TestGaudiPluginPath(GaudiExeTest):
    command = ["gaudirun.py", "../../options/CounterAlg.py"]
    reference = "refs/CounterAlg.yaml"

    @classmethod
    def update_env(cls, env):
        plugin_path = env["GAUDI_PLUGIN_PATH"].split(":")
        env["LD_LIBRARY_PATH"] = ":".join(
            path
            for path in env.get("LD_LIBRARY_PATH", "").split(":")
            # ensure the plugin path directories are not in LD_LIBRARY_PATH
            if path not in plugin_path
            # but we need to keep the GaudiKernel directory
            or "GaudiKernel" in path
        )
