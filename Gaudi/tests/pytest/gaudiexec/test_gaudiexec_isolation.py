#####################################################################################
# (c) Copyright 2026 CERN for the benefit of the LHCb and ATLAS collaborations      #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                            #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################
"""Tests of generating the configuration in a separate process."""

import os
import re
import signal
import subprocess
import sys
from pathlib import Path

import pytest

HERE = Path(__file__).parent
OPTIONS_FN = str(HERE / "example.yaml")
EXAMPLES = "gaudiexec_examples.examples"


def run_gaudiexec(*args, **kwargs):
    kwargs.setdefault("stdout", subprocess.PIPE)
    kwargs.setdefault("stderr", subprocess.PIPE)
    return subprocess.run(
        [sys.executable, "-m", "Gaudi.Exec", *args],
        cwd=HERE,
        check=False,
        text=True,
        **kwargs,
    )


@pytest.mark.parametrize("code", [0, 3])
def test_exit_code(code):
    proc = run_gaudiexec(f"{EXAMPLES}:exit_with_code", OPTIONS_FN, str(code))
    assert proc.returncode == code, proc


def test_killed_by_signal():
    proc = run_gaudiexec(f"{EXAMPLES}:killed_by_signal", OPTIONS_FN)
    assert proc.returncode == 128 + signal.SIGKILL, proc
    assert "terminated by signal 9" in proc.stderr


def test_error_exit_code():
    proc = run_gaudiexec(f"{EXAMPLES}:bad_function", OPTIONS_FN)
    assert proc.returncode == 1, proc
    assert "TypeError: Something is wrong" in proc.stderr
    assert "Failed to call" in proc.stderr


def test_configuration_process():
    proc = run_gaudiexec(f"{EXAMPLES}:report_pid", OPTIONS_FN)
    assert proc.returncode == 0, proc
    config_pid = int(re.search(r"config_pid=(\d+)", proc.stdout).group(1))
    assert "Application Manager Terminated successfully" in proc.stdout
    # The configuration is generated in a different process which has exited
    # by the time the application runs
    assert not os.path.exists(f"/proc/{config_pid}")


def test_pdb():
    """pdb works in the process generating the configuration"""
    proc = run_gaudiexec(
        f"{EXAMPLES}:with_breakpoint",
        OPTIONS_FN,
        input='print(f"{with_breakpoint.__module__=}")\nc\n',
        stderr=subprocess.STDOUT,
    )
    assert "Pdb)" in proc.stdout
    assert f"with_breakpoint.__module__='{EXAMPLES}'" in proc.stdout
    assert proc.returncode == 0, proc.stdout
    assert "Application Manager Terminated successfully" in proc.stdout


def test_pdb_quit():
    proc = run_gaudiexec(
        f"{EXAMPLES}:with_breakpoint",
        OPTIONS_FN,
        input="q\n",
        stderr=subprocess.STDOUT,
    )
    assert proc.returncode == 1, proc.stdout
    assert "Traceback" not in proc.stdout
