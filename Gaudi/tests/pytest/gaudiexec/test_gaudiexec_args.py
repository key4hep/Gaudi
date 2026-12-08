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
"""Tests of the gaudiexec command line grammar."""

import subprocess
import sys
from pathlib import Path

import pytest

from Gaudi.Exec.cli import parse_args

HERE = Path(__file__).parent
OPTIONS_FN = str(HERE / "example.yaml")


@pytest.mark.parametrize(
    "argv,expected",
    [
        # Minimal
        [["f:g", "o.yaml"], {"function": "f:g", "options": "o.yaml", "extra_args": []}],
        # Extra arguments are passed verbatim, including ones that look like options
        [["f:g", "o.yaml", "a", "b"], {"extra_args": ["a", "b"]}],
        [["f:g", "o.yaml", "--foo"], {"extra_args": ["--foo"]}],
        [["f:g", "o.yaml", "-x", "y"], {"extra_args": ["-x", "y"]}],
        [
            ["f:g", "o.yaml", "a", "--dry-run", "b"],
            {"extra_args": ["a", "--dry-run", "b"], "dry_run": False},
        ],
        [
            ["f:g", "o.yaml", "--dry-run"],
            {"extra_args": ["--dry-run"], "dry_run": False},
        ],
        [["f:g", "o.yaml", "--"], {"extra_args": ["--"]}],
        [["f:g", "o.yaml", "--", "--foo"], {"extra_args": ["--", "--foo"]}],
        [
            ["f:g", "o.yaml", "--with-defaults"],
            {"extra_args": ["--with-defaults"], "with_defaults": False},
        ],
        # gaudiexec options come before FUNCTION
        [["--dry-run", "f:g", "o.yaml", "x"], {"dry_run": True, "extra_args": ["x"]}],
        [["--export", "-", "f:g", "o.yaml"], {"export": "-", "function": "f:g"}],
        [
            ["--export=out.json", "f:g", "o.yaml"],
            {"export": "out.json", "function": "f:g"},
        ],
        [["--app-type", "Foo::App", "f:g", "o.yaml"], {"app_type": "Foo::App"}],
        [
            ["--override-option-class", "m:C", "f:g", "o.yaml"],
            {"override_option_class": "m:C"},
        ],
        [
            ["--with-defaults", "--dry-run", "f:g", "o.yaml"],
            {"with_defaults": True, "dry_run": True},
        ],
        # "--" ends gaudiexec options before FUNCTION
        [
            ["--dry-run", "--", "f:g", "o.yaml", "--foo"],
            {"dry_run": True, "function": "f:g", "extra_args": ["--foo"]},
        ],
        [
            ["--", "f:g", "o.yaml", "--dry-run"],
            {"dry_run": False, "extra_args": ["--dry-run"]},
        ],
    ],
)
def test_grammar(argv, expected):
    args = vars(parse_args(argv))
    for key, value in expected.items():
        assert args[key] == value, (key, args)


@pytest.mark.parametrize(
    "argv,message",
    [
        [[], "the following arguments are required"],
        [["f:g"], "the following arguments are required: OPTIONS"],
        [["--dry-run"], "the following arguments are required"],
        # Options are not abbreviated
        [["--with", "f:g", "o.yaml"], "unrecognized arguments: --with"],
        [["--unknown", "f:g", "o.yaml"], "unrecognized arguments: --unknown"],
        [["--export", "out.txt", "f:g", "o.yaml"], "unrecognised export format '.txt'"],
    ],
)
def test_grammar_errors(capsys, argv, message):
    with pytest.raises(SystemExit) as excinfo:
        parse_args(argv)
    assert excinfo.value.code == 2
    assert message in capsys.readouterr().err


def test_help():
    proc = subprocess.run(
        [sys.executable, "-m", "Gaudi.Exec", "--help"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0, proc
    assert "usage: gaudiexec" in proc.stdout
    assert "passed verbatim" in proc.stdout


def test_extra_args_reach_function():
    proc = subprocess.run(
        [
            sys.executable,
            "-m",
            "Gaudi.Exec",
            "--dry-run",
            "gaudiexec_examples.examples:print_args",
            OPTIONS_FN,
            "positional",
            "--dry-run",
            "--",
            "-x",
        ],
        cwd=HERE,
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0, proc
    assert "args=['positional', '--dry-run', '--', '-x']" in proc.stdout
    assert "this is a dry-run" in proc.stderr
