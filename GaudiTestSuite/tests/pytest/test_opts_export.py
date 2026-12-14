# SPDX-FileCopyrightText: 2021 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from ast import literal_eval
from pathlib import Path
from tempfile import NamedTemporaryFile

import pytest


def run_gaudi(*args, **kwargs):
    """
    Helper to simplify the invocation of gaudirun.py in tests.
    """
    from subprocess import run

    cmd = ["gaudirun.py"]
    cmd.extend(str(x) for x in args)

    print("running", cmd)
    return run(cmd, **kwargs)


# Extra options to test usage of ToolHandleArray as Properties
# The  ThreaPoolSvc is used for its ThreadInitTools property of type PrivateToolHandleArray
extraOpts = [
    "--option=from GaudiHive.GaudiHiveConf import ThreadPoolSvc",
    '--option=ApplicationMgr().ExtSvc.append(ThreadPoolSvc("ThreadPoolSvc",ThreadInitTools=["NonExistingTool"]))',
]


def gen_opts_dict(options, extra=[]):
    with NamedTemporaryFile(mode="w+", suffix=".py") as tmp:
        p = run_gaudi(
            "--dry-run", "--output", tmp.name, options, *extra, capture_output=True
        )
        # make sure there are no warnings while loading generated options
        assert p.stderr == b""
        return literal_eval(tmp.read())


options = [
    Path(__file__).parent.parent.parent
    / "options"
    / "FunctionalAlgorithms"
    / "ProduceConsume.py",
]


@pytest.fixture(scope="module", params=options)
def options_expected(request):
    yield request.param, gen_opts_dict(request.param, extraOpts)


@pytest.mark.parametrize("filetype", ["opts", "pkl", "json", "yaml", "yml"])
def test_opts_dump(filetype, options_expected):
    opts, expected = options_expected
    with NamedTemporaryFile(suffix=f".{filetype}") as dump:
        run_gaudi("--dry-run", "--output", dump.name, opts, *extraOpts)
        configuration = gen_opts_dict(dump.name)
        assert configuration == expected
