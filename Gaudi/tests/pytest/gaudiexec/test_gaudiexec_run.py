# SPDX-FileCopyrightText: 2026 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
"""Tests of running the application from saved options, --gdb and --wrap."""

import os
import shutil
import subprocess
import sys
from pathlib import Path

import pytest

HERE = Path(__file__).parent
OPTIONS_FN = str(HERE / "example.yaml")
EXAMPLES = "gaudiexec_examples.examples"
SUCCESS_MSG = "Application Manager Terminated successfully"


def run_python(*args, **kwargs):
    kwargs.setdefault("stdout", subprocess.PIPE)
    kwargs.setdefault("stderr", subprocess.PIPE)
    return subprocess.run(
        [sys.executable, "-m", *args], cwd=HERE, check=False, text=True, **kwargs
    )


@pytest.mark.parametrize("ext", [".json", ".yaml"])
def test_rerun_exported(tmp_path, ext):
    exported = tmp_path / f"options{ext}"
    proc = run_python(
        "Gaudi.Exec",
        "--dry-run",
        "--export",
        str(exported),
        f"{EXAMPLES}:do_nothing",
        OPTIONS_FN,
    )
    assert proc.returncode == 0, proc
    assert SUCCESS_MSG not in proc.stdout

    proc = run_python("Gaudi.Exec.run", str(exported))
    assert proc.returncode == 0, proc
    assert SUCCESS_MSG in proc.stdout


def test_run_invalid_file(tmp_path):
    bad = tmp_path / "bad.json"
    bad.write_text("[1, 2]")
    proc = run_python("Gaudi.Exec.run", str(bad))
    assert proc.returncode == 2, proc
    assert "does not contain a mapping" in proc.stderr


def test_wrap():
    wrapper = 'sh -c \'echo WRAPPED: "$@"; exec "$@"\' --'
    proc = run_python(
        "Gaudi.Exec", "--wrap", wrapper, f"{EXAMPLES}:report_pid", OPTIONS_FN
    )
    assert proc.returncode == 0, proc
    # The configuration is generated before the wrapper is started
    assert proc.stdout.index("config_pid=") < proc.stdout.index("WRAPPED:")
    assert "-m Gaudi.Exec.run" in proc.stdout
    assert SUCCESS_MSG in proc.stdout


def test_wrap_exit_code():
    proc = run_python(
        "Gaudi.Exec",
        "--wrap",
        "sh -c 'exit 7' --",
        f"{EXAMPLES}:do_nothing",
        OPTIONS_FN,
    )
    assert proc.returncode == 7, proc


def test_wrap_missing_command():
    proc = run_python(
        "Gaudi.Exec",
        "--wrap",
        "this-command-does-not-exist",
        f"{EXAMPLES}:do_nothing",
        OPTIONS_FN,
    )
    assert proc.returncode == 127, proc
    assert "Failed to start 'this-command-does-not-exist'" in proc.stderr


@pytest.mark.skipif(os.geteuid() == 0, reason="root can search any directory")
def test_wrap_missing_command_unsearchable_path(tmp_path):
    # A directory in PATH which cannot be searched (e.g. on AFS without a
    # token) must not turn a missing command into a permission error
    unsearchable = tmp_path / "unsearchable"
    unsearchable.mkdir(mode=0)
    try:
        proc = run_python(
            "Gaudi.Exec",
            "--wrap",
            "this-command-does-not-exist",
            f"{EXAMPLES}:do_nothing",
            OPTIONS_FN,
            env={**os.environ, "PATH": f"{unsearchable}:{os.environ['PATH']}"},
        )
    finally:
        unsearchable.chmod(0o755)
    assert proc.returncode == 127, proc
    assert "Failed to start 'this-command-does-not-exist'" in proc.stderr


def test_gdb_and_wrap_are_exclusive():
    proc = run_python(
        "Gaudi.Exec", "--gdb", "--wrap", "env", f"{EXAMPLES}:do_nothing", OPTIONS_FN
    )
    assert proc.returncode == 2, proc
    assert "not allowed with argument" in proc.stderr


def gdb_can_run_programs():
    """Check that gdb is available and allowed to trace processes.

    Containers often forbid ptrace, in which case gdb cannot start programs.
    """
    if shutil.which("gdb") is None:
        return False
    proc = subprocess.run(
        ["gdb", "-q", "-batch", "-ex", "run", "--args", sys.executable, "-c", ""],
        stdin=subprocess.DEVNULL,
        capture_output=True,
        text=True,
        check=False,
    )
    return "exited normally" in proc.stdout


@pytest.mark.skipif(
    not gdb_can_run_programs(), reason="gdb is not available or cannot trace"
)
def test_gdb():
    proc = run_python(
        "Gaudi.Exec",
        "--gdb",
        f"{EXAMPLES}:report_pid",
        OPTIONS_FN,
        # gdb reads commands from stdin when it is not a terminal
        input="run\nquit\n",
    )
    assert proc.returncode == 0, proc
    assert "Starting gdb" in proc.stderr
    assert proc.stdout.index("config_pid=") < proc.stdout.index(SUCCESS_MSG)
