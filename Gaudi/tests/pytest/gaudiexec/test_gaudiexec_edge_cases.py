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
"""Tests of configuration conversion, module loading and wrapper edge cases."""

import json
import os
import re
import subprocess
import sys
from pathlib import Path

import pytest

from Gaudi.Exec import GaudiExecError
from Gaudi.Exec.cli import parse_args
from Gaudi.Exec.loading import FunctionLoader, load_options

HERE = Path(__file__).parent
OPTIONS_FN = str(HERE / "example.yaml")
EXAMPLES = "gaudiexec_examples.examples"
EXAMPLES_FILE = str(HERE / "gaudiexec_examples" / "examples.py")
SUCCESS_MSG = "Application Manager Terminated successfully"


def run_gaudiexec(*args, **kwargs):
    kwargs.setdefault("stdout", subprocess.PIPE)
    kwargs.setdefault("stderr", subprocess.PIPE)
    kwargs.setdefault("cwd", HERE)
    return subprocess.run(
        [sys.executable, "-m", "Gaudi.Exec", *args], check=False, text=True, **kwargs
    )


def export_both_styles(tmp_path, old_value, new_value, *flags):
    out = tmp_path / "out.json"
    proc = run_gaudiexec(
        "--dry-run",
        "--export",
        str(out),
        *flags,
        f"{EXAMPLES}:both_styles",
        OPTIONS_FN,
        old_value,
        new_value,
    )
    return proc, json.loads(out.read_text()) if out.exists() else None


@pytest.mark.parametrize("value", ["%M", "it's", 'say "hi"', r"back\slash \n"])
def test_same_value_in_both_styles(tmp_path, value):
    proc, opts = export_both_styles(tmp_path, value, value)
    assert proc.returncode == 0, proc


def test_same_value_runs_differently(tmp_path):
    """GaudiConfig2 escapes control characters which Gaudi does not unescape,
    so the same Python string gives different values and is a conflict"""
    proc, _ = export_both_styles(tmp_path, "tab\tnewline\n", "tab\tnewline\n")
    assert proc.returncode == 1, proc
    assert "Conflicting old and new style configuration" in proc.stderr


@pytest.mark.parametrize(
    "value", ["%M", "it's", 'say "hi"', r"back\slash \n", "tab\tnewline\n"]
)
def test_old_style_string_encoding(tmp_path, value):
    proc, opts = export_both_styles(tmp_path, value, "-")
    assert proc.returncode == 0, proc
    # Only backslashes and double quotes are escaped
    expected = value.replace("\\", "\\\\").replace('"', '\\"')
    assert opts["MessageSvc.Format"] == f'"{expected}"'


def test_conflicting_styles(tmp_path):
    proc, _ = export_both_styles(tmp_path, "old", "new")
    assert proc.returncode == 1, proc
    assert "MessageSvc.Format: \"old\" -> 'new'" in proc.stderr
    assert "Conflicting old and new style configuration" in proc.stderr


def test_with_defaults_mixed_styles(tmp_path):
    """Defaults of old style configurables are not treated as conflicts"""
    proc, opts = export_both_styles(tmp_path, "-", "-", "--with-defaults")
    assert proc.returncode == 0, proc
    # Explicitly set new style value wins over the old style default
    assert opts["MessageSvc.OutputLevel"] == "3"
    assert "MessageSvc.Format" in opts


def test_app_name_from_environment(tmp_path):
    out = tmp_path / "out.json"
    env = {**os.environ, "GAUDIAPPNAME": "MyApp", "GAUDIAPPVERSION": "v1r2"}
    proc = run_gaudiexec(
        "--dry-run", "--export", str(out), f"{EXAMPLES}:do_nothing", OPTIONS_FN, env=env
    )
    assert proc.returncode == 0, proc
    opts = json.loads(out.read_text())
    assert opts["ApplicationMgr.AppName"] == '"MyApp"'
    assert opts["ApplicationMgr.AppVersion"] == '"v1r2"'


def test_app_name_with_defaults(tmp_path):
    out = tmp_path / "out.json"
    env = {**os.environ, "GAUDIAPPNAME": "MyApp", "GAUDIAPPVERSION": "v1r2"}
    proc = run_gaudiexec(
        "--dry-run",
        "--with-defaults",
        "--export",
        str(out),
        f"{EXAMPLES}:do_nothing",
        OPTIONS_FN,
        env=env,
    )
    assert proc.returncode == 0, proc
    opts = json.loads(out.read_text())
    assert opts["ApplicationMgr.AppName"] == '"MyApp"'
    assert opts["ApplicationMgr.AppVersion"] == '"v1r2"'
    assert "ApplicationMgr.OutputLevel" in opts


def test_opts_export_is_valid(tmp_path):
    """New style values in Python repr syntax are converted for .opts files"""
    out = tmp_path / "out.opts"
    proc = run_gaudiexec(
        "--dry-run",
        "--export",
        str(out),
        f"{EXAMPLES}:both_styles",
        OPTIONS_FN,
        "-",
        'it\'s "q"',
    )
    assert proc.returncode == 0, proc
    assert 'MessageSvc.Format = "it\'s \\"q\\"";' in out.read_text()
    proc = subprocess.run(
        ["gaudirun.py", "-n", "--all-opts", str(out)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0, proc


def test_configurable_users(tmp_path):
    """ConfigurableUsers are applied within the context and not exported"""
    out = tmp_path / "out.json"
    proc = run_gaudiexec(
        "--dry-run", "--export", str(out), f"{EXAMPLES}:with_cu", OPTIONS_FN
    )
    assert proc.returncode == 0, proc
    opts = json.loads(out.read_text())
    assert opts["MessageSvc.Format"] == '"applied in context"'
    assert not any(k.startswith("ExampleCU.") for k in opts)


def test_parent_atexit_not_run_in_child(tmp_path):
    script = tmp_path / "wrapper.py"
    script.write_text(
        "import atexit, sys\n"
        "atexit.register(print, 'parent atexit')\n"
        "from Gaudi.Exec.cli import main\n"
        "sys.exit(main())\n"
    )
    proc = subprocess.run(
        [
            sys.executable,
            str(script),
            "--dry-run",
            f"{EXAMPLES}:do_nothing",
            OPTIONS_FN,
        ],
        cwd=HERE,
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0, proc
    assert proc.stdout.count("parent atexit") == 1


def test_c_stdio_flushed():
    proc = run_gaudiexec("--dry-run", f"{EXAMPLES}:c_printf", OPTIONS_FN)
    assert proc.returncode == 0, proc
    assert "printed from C" in proc.stdout


def test_wrap_sigint_not_ignored():
    code = "import signal, sys; print(signal.getsignal(signal.SIGINT)); sys.exit(0)"
    wrapper = f"{sys.executable} -c {code!r}"
    proc = run_gaudiexec("--wrap", wrapper, f"{EXAMPLES}:do_nothing", OPTIONS_FN)
    assert proc.returncode == 0, proc
    assert "default_int_handler" in proc.stdout


def test_warn_misplaced_option(capsys):
    args = parse_args(["f:g", "o.yaml", "--dry-run", "--export=x.json", "--other"])
    assert args.extra_args == ["--dry-run", "--export=x.json", "--other"]
    err = capsys.readouterr().err
    assert "'--dry-run' is passed to the function" in err
    assert "'--export=x.json' is passed to the function" in err
    assert "--other" not in err


@pytest.mark.parametrize(
    "function_spec,options_spec",
    [
        [f"{EXAMPLES_FILE}:count_loads", ":options_data"],
        [f"{EXAMPLES_FILE}:count_loads", f"{EXAMPLES_FILE}:options_data"],
        [f"{EXAMPLES}:count_loads", ":options_data"],
        [f"{EXAMPLES}:count_loads", f"{EXAMPLES}:mapping_data"],
    ],
)
def test_module_loaded_once(function_spec, options_spec):
    proc = run_gaudiexec("--dry-run", function_spec, options_spec)
    assert proc.returncode == 0, proc
    assert "loads=1" in proc.stdout


def test_mapping_options_source(monkeypatch):
    monkeypatch.syspath_prepend(str(HERE))
    options = load_options(FunctionLoader(f"{EXAMPLES}:do_nothing"), ":mapping_data")
    assert options.message == "from a mapping"


def test_atexit_in_child(tmp_path):
    marker = tmp_path / "marker"
    proc = run_gaudiexec(
        "--dry-run", f"{EXAMPLES}:register_atexit", OPTIONS_FN, str(marker)
    )
    assert proc.returncode == 0, proc
    assert marker.read_text() == "atexit ran"


def test_dash_leading_options_after_double_dash():
    args = parse_args(["--", "f.py:job", "-o.yaml", "x"])
    assert (args.function, args.options, args.extra_args) == (
        "f.py:job",
        "-o.yaml",
        ["x"],
    )


def test_export_without_extension(tmp_path):
    out = tmp_path / "out"
    proc = run_gaudiexec(
        "--dry-run", "--export", str(out), f"{EXAMPLES}:do_nothing", OPTIONS_FN
    )
    assert proc.returncode == 0, proc
    assert "ApplicationMgr.EvtMax = 0;" in out.read_text()


def test_wrap_invalid_quoting():
    proc = run_gaudiexec("--wrap", "'oops", f"{EXAMPLES}:report_pid", OPTIONS_FN)
    assert proc.returncode == 2, proc
    assert "invalid --wrap command" in proc.stderr
    # The configuration was not generated
    assert "config_pid" not in proc.stdout


def test_wrap_not_executable(tmp_path):
    not_executable = tmp_path / "not-executable"
    not_executable.write_text("")
    proc = run_gaudiexec(
        "--wrap", str(not_executable), f"{EXAMPLES}:do_nothing", OPTIONS_FN
    )
    assert proc.returncode == 126, proc
    assert "Failed to start" in proc.stderr
    assert "Traceback" not in proc.stderr


def test_wrap_terminated_cleans_up(tmp_path):
    env = {**os.environ, "TMPDIR": str(tmp_path)}
    proc = subprocess.Popen(
        [
            sys.executable,
            "-m",
            "Gaudi.Exec",
            "--wrap",
            'sh -c \'trap "echo got TERM; exit 3" TERM; echo started; '
            "sleep 60 & wait' --",
            f"{EXAMPLES}:do_nothing",
            OPTIONS_FN,
        ],
        cwd=HERE,
        env=env,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
    )
    assert proc.stdout.readline().strip() == "started"
    assert list(tmp_path.glob("gaudiexec-*"))
    proc.terminate()
    proc.wait(timeout=30)
    # The command is stopped with SIGTERM and its exit status is returned
    assert proc.stdout.read().strip() == "got TERM"
    assert proc.returncode == 3
    assert not list(tmp_path.glob("gaudiexec-*"))


def test_main_api(capfd, monkeypatch):
    """main() arguments used by wrappers such as LHCb's lbexec"""
    from Gaudi.Exec import main

    monkeypatch.chdir(HERE)
    monkeypatch.syspath_prepend(str(HERE))
    argv = ["--dry-run"]
    code = main(
        argv + [f"{EXAMPLES}:no_type_hint", OPTIONS_FN, "--dry-run"],
        prog="mywrapper",
        warn_misplaced_options=False,
    )
    assert code == 1
    err = capfd.readouterr().err
    assert "has no type hint" in err
    assert "is passed to the function" not in err
    with pytest.raises(SystemExit):
        main(["--unknown"], prog="mywrapper")
    assert "usage: mywrapper" in capfd.readouterr().err


def test_run_does_not_need_pydantic(tmp_path):
    """Starting the application doesn't import pydantic"""
    code = (
        "import sys, Gaudi.Exec.cli, Gaudi.Exec.run;"
        "assert 'pydantic' not in sys.modules"
    )
    subprocess.run([sys.executable, "-c", code], check=True)


def test_generator_with_defaults(tmp_path):
    out = tmp_path / "out.json"
    proc = run_gaudiexec(
        "--dry-run",
        "--with-defaults",
        "--export",
        str(out),
        f"{EXAMPLES}:as_generator",
        OPTIONS_FN,
    )
    assert proc.returncode == 0, proc
    opts = json.loads(out.read_text())
    assert opts["ApplicationMgr.EvtMax"] == "0"
    assert opts["MessageSvc.OutputLevel"] == "3"


def welcome_name(stdout):
    lines = [line for line in stdout.splitlines() if "Welcome to " in line]
    assert lines, stdout
    # The banner ends with " version X" if ApplicationMgr.AppVersion is set,
    # otherwise with " (GaudiCoreSvc vXrY)"
    m = re.search(r"Welcome to (.*?)(?: version .*| \(GaudiCoreSvc [^)]*\))$", lines[0])
    assert m, lines[0]
    return m.group(1)


@pytest.mark.parametrize("style", ["old", "new"])
@pytest.mark.parametrize("name", [r"x\d", 'say "hi"', "it's"])
def test_opts_export_round_trip(tmp_path, style, name):
    """The job run from an exported .opts file has the same values"""
    out = tmp_path / "out.opts"
    proc = run_gaudiexec(
        "--export", str(out), f"{EXAMPLES}:set_app_name", OPTIONS_FN, name, style
    )
    assert proc.returncode == 0, proc
    assert welcome_name(proc.stdout) == name
    proc = subprocess.run(
        ["gaudirun.py", str(out)], capture_output=True, text=True, check=False
    )
    assert proc.returncode == 0, proc
    assert welcome_name(proc.stdout) == name


@pytest.mark.parametrize(
    "function",
    [
        "annotated:uses_type_checking_import",
        "annotated:partial_job",
        "annotated:callable_job",
    ],
)
def test_annotations_and_callables(function):
    proc = run_gaudiexec("--dry-run", f"gaudiexec_examples.{function}", OPTIONS_FN)
    assert proc.returncode == 0, proc


def test_unresolvable_options_hint():
    proc = run_gaudiexec(
        "--dry-run", "gaudiexec_examples.annotated:unresolvable", OPTIONS_FN
    )
    assert proc.returncode == 1, proc
    assert "Failed to resolve the options type hint 'NotDefined'" in proc.stderr
    assert "Traceback" not in proc.stderr


def test_non_ascii_options(tmp_path):
    out = tmp_path / "out.json"
    proc = run_gaudiexec(
        "--export", str(out), f"{EXAMPLES}:set_app_name", OPTIONS_FN, "M\u00fcon", "new"
    )
    assert proc.returncode == 1, proc
    assert "Options must only contain ASCII characters" in proc.stderr
    assert "ApplicationMgr.AppName" in proc.stderr
    assert not out.exists()


def test_empty_options_source(monkeypatch):
    monkeypatch.syspath_prepend(str(HERE))
    with pytest.raises(GaudiExecError, match="Unrecognised options source ''"):
        load_options(FunctionLoader(f"{EXAMPLES}:do_nothing"), "")


def test_export_directory_missing(tmp_path):
    proc = run_gaudiexec(
        "--export",
        str(tmp_path / "missing" / "out.json"),
        f"{EXAMPLES}:report_pid",
        OPTIONS_FN,
    )
    assert proc.returncode == 2, proc
    assert "does not exist" in proc.stderr
    assert "config_pid" not in proc.stdout


def test_py_submodule(monkeypatch, tmp_path):
    """'pkg.py' is the submodule 'py' of 'pkg' if there is no file 'pkg.py'"""
    (tmp_path / "pkg").mkdir()
    (tmp_path / "pkg" / "__init__.py").write_text("")
    (tmp_path / "pkg" / "py.py").write_text("def job(options):\n    pass\n")
    monkeypatch.chdir(tmp_path)
    monkeypatch.delitem(sys.modules, "pkg", raising=False)
    monkeypatch.delitem(sys.modules, "pkg.py", raising=False)
    assert FunctionLoader("pkg.py:job").function.__module__ == "pkg.py"


@pytest.mark.parametrize("spec", ["missing.py:job", "sub/missing.py:job"])
def test_missing_file(capsys, monkeypatch, tmp_path, spec):
    monkeypatch.chdir(tmp_path)
    with pytest.raises(GaudiExecError, match="is neither an existing file nor an"):
        FunctionLoader(spec)
    err = capsys.readouterr().err
    assert "Traceback" not in err
    assert "assuming" not in err


def test_missing_module(capsys):
    with pytest.raises(GaudiExecError, match="No module named 'no_such_module'"):
        FunctionLoader("no_such_module.sub:job")
    assert "Traceback" not in capsys.readouterr().err


def test_missing_dependency(capsys, monkeypatch, tmp_path):
    """A module which fails to import a dependency shows the traceback"""
    (tmp_path / "needs_missing.py").write_text("import no_such_dependency\n")
    monkeypatch.chdir(tmp_path)
    monkeypatch.delitem(sys.modules, "needs_missing", raising=False)
    with pytest.raises(GaudiExecError, match="Failed to import 'needs_missing'"):
        FunctionLoader("needs_missing:job")
    assert "No module named 'no_such_dependency'" in capsys.readouterr().err
