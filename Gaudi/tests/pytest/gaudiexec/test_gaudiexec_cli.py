#####################################################################################
# (c) Copyright 2022-2026 CERN for the benefit of the LHCb and ATLAS collaborations #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                            #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################
import subprocess
import sys
from pathlib import Path

import pytest
import yaml

from Gaudi.Exec import GaudiExecError, generate_options
from Gaudi.Exec.cli import main
from Gaudi.Exec.loading import FunctionLoader, load_options

HERE = Path(__file__).parent
EXAMPLES_DIR = HERE / "gaudiexec_examples"
EXAMPLES = "gaudiexec_examples.examples"
EXAMPLES_FILE = str(EXAMPLES_DIR / "examples.py")
GAUDIEXEC_CMD = ["gaudiexec"]
OPTIONS_FN = str(HERE / "example.yaml")
FUNCTION_SPEC = f"{EXAMPLES}:do_nothing"
GAUDIEXEC_EXAMPLE_ARGS = [FUNCTION_SPEC, OPTIONS_FN]
SUCCESS_MSG = "Application Manager Terminated successfully"


@pytest.fixture(autouse=True)
def examples_on_path(monkeypatch):
    monkeypatch.syspath_prepend(str(HERE))


@pytest.fixture
def example_options():
    from gaudiexec_examples.examples import ExampleOptions

    return ExampleOptions(evt_max=100)


def run_gaudiexec(*args, **kwargs):
    """Run gaudiexec in a subprocess from the directory containing the examples"""
    kwargs.setdefault("stdout", subprocess.PIPE)
    kwargs.setdefault("stderr", subprocess.PIPE)
    return subprocess.run(
        [sys.executable, "-m", "Gaudi.Exec", *args],
        cwd=HERE,
        check=False,
        text=True,
        **kwargs,
    )


@pytest.mark.parametrize(
    "depth,spec,message",
    [
        # Missing ":NAME", nothing is imported (broken/__init__.py would fail)
        [0, "examples.py", "expected MODULE:NAME, e.g. 'examples.py:NAME'"],
        [0, "broken/examples.py", "e.g. 'broken/examples.py:NAME'"],
        [1, "gaudiexec_examples.examples", "e.g. 'gaudiexec_examples.examples:NAME'"],
        # Misspelt function names
        [
            0,
            "examples:do_nothin",
            "has no attribute 'do_nothin', did you mean 'do_nothing'\\?",
        ],
        [
            1,
            "gaudiexec_examples/examples.py:do_something",
            "has no attribute 'do_something', did you mean .*'do_something_2022'",
        ],
        [
            0,
            "examples:not_close_to_anything",
            "has no attribute 'not_close_to_anything'$",
        ],
    ],
)
def test_invalid_function(capsys, monkeypatch, depth, spec, message):
    monkeypatch.chdir(EXAMPLES_DIR)
    for _ in range(depth):
        monkeypatch.chdir("..")
    with pytest.raises(GaudiExecError, match=message):
        FunctionLoader(spec)
    captured = capsys.readouterr()
    assert captured.out == ""
    assert captured.err == ""


def test_invalid_function_not_a_py_file(monkeypatch, tmp_path):
    monkeypatch.chdir(tmp_path)
    (tmp_path / "gaudiexec_test_not_a_py_file").write_text("def f(options): pass\n")
    with pytest.raises(GaudiExecError, match="only files ending with '.py'"):
        FunctionLoader("gaudiexec_test_not_a_py_file:f")


def test_import_exception(capsys, monkeypatch):
    monkeypatch.chdir(EXAMPLES_DIR)
    with pytest.raises(GaudiExecError, match="Failed to import 'broken'"):
        FunctionLoader("broken:something")
    captured = capsys.readouterr()
    assert captured.out == ""
    assert "Traceback (most recent call last):" in captured.err
    assert "gaudiexec_examples/broken/__init__.py" in captured.err
    assert "This module is broken" in captured.err
    assert len(captured.err.split("\n")) < 10, "The traceback failed to truncate!"


def test_function_exception(capsys, example_options):
    function_spec = FunctionLoader(f"{EXAMPLES}:bad_function")
    with pytest.raises(GaudiExecError, match="Failed to call"):
        function_spec(example_options)
    captured = capsys.readouterr()
    assert captured.out == ""
    assert "Traceback (most recent call last):" in captured.err
    assert ", in bad_function" in captured.err
    assert "TypeError: Something is wrong" in captured.err
    assert len(captured.err.split("\n")) < 10, "The traceback failed to truncate!"


def test_function_exception_from_file(capsys, example_options):
    function_spec = FunctionLoader(f"{EXAMPLES_FILE}:bad_function")
    with pytest.raises(GaudiExecError, match="Failed to call"):
        function_spec(example_options)
    captured = capsys.readouterr()
    assert ", in bad_function" in captured.err
    assert len(captured.err.split("\n")) < 10, "The traceback failed to truncate!"


def test_function_exception_chain(capsys, example_options):
    function_spec = FunctionLoader(f"{EXAMPLES}:execption_with_chain")
    with pytest.raises(GaudiExecError):
        function_spec(example_options)
    captured = capsys.readouterr()
    assert captured.out == ""
    assert "During handling of the above exception" in captured.err
    assert 'raise Exception("Exception 1")' in captured.err
    assert 'raise Exception("Exception 2")' in captured.err
    assert 'raise Exception("Exception 3")' in captured.err
    assert len(captured.err.split("\n")) < 25, "The traceback failed to truncate!"


def test_invalid_return_type(example_options):
    function_spec = FunctionLoader(f"{EXAMPLES}:return_none")
    with pytest.raises(GaudiExecError, match="returned NoneType, expected"):
        generate_options(function_spec, example_options)


@pytest.mark.parametrize("function", ["do_nothing", "as_mapping"])
def test_valid_return_type(capsys, example_options, function):
    function_spec = FunctionLoader(f"{EXAMPLES}:{function}")
    opts = generate_options(function_spec, example_options)
    assert opts["ApplicationMgr.EvtMax"] == "100"
    assert opts["ApplicationMgr.JobOptionsType"] == '"NONE"'
    captured = capsys.readouterr()
    assert captured.out == ""


def test_context_hook(monkeypatch, example_options):
    from contextlib import contextmanager

    observed = []

    @contextmanager
    def gaudiexec_context(self):
        observed.append("enter")
        yield
        observed.append("exit")

    monkeypatch.setattr(
        type(example_options), "gaudiexec_context", gaudiexec_context, raising=True
    )
    function_spec = FunctionLoader(f"{EXAMPLES}:do_nothing")
    generate_options(function_spec, example_options)
    assert observed == ["enter", "exit"]


def test_no_type_hint():
    with pytest.raises(GaudiExecError) as excinfo:
        load_options(FunctionLoader(f"{EXAMPLES}:no_type_hint"), OPTIONS_FN)
    message = str(excinfo.value)
    assert "examples.py:" in message
    assert "the first parameter of" in message
    assert "('options') has no type hint" in message
    assert "def no_type_hint(options: MyOptions):" in message


def test_bad_type_hint():
    with pytest.raises(GaudiExecError, match="must be a pydantic model"):
        load_options(FunctionLoader(f"{EXAMPLES}:bad_type_hint"), OPTIONS_FN)


def test_options_file_not_found():
    with pytest.raises(GaudiExecError, match="i-am-missing.yaml does not exist"):
        load_options(FunctionLoader(FUNCTION_SPEC), "i-am-missing.yaml")


def test_plus_in_options_file_name(tmp_path):
    """A '+' is part of the file name, not a separator"""
    options_fn = tmp_path / "with+plus.yaml"
    options_fn.write_text(Path(OPTIONS_FN).read_text())
    options = load_options(FunctionLoader(FUNCTION_SPEC), str(options_fn))
    assert options.evt_max == 0
    with pytest.raises(GaudiExecError, match=r"\+i-am-missing.yaml does not exist"):
        load_options(FunctionLoader(FUNCTION_SPEC), f"{OPTIONS_FN}+i-am-missing.yaml")


def test_options_invalid(capsys, tmp_path):
    reference_options = yaml.safe_load(Path(OPTIONS_FN).read_text())
    options = {}
    key_corrections = {}
    for i, (k, v) in enumerate(reference_options.items()):
        if i % 2 == 0:
            options[k] = v
        else:
            bad_key = f"{k[:-3]}{-2}{-3}{k[-1]}"
            key_corrections[bad_key] = k
            options[bad_key] = v
    options_fn = tmp_path / "options.yaml"
    options_fn.write_text(yaml.safe_dump(options))

    with pytest.raises(GaudiExecError, match="Failed to validate options"):
        load_options(FunctionLoader(FUNCTION_SPEC), str(options_fn))

    captured = capsys.readouterr()
    assert captured.out == ""
    assert "Failed to validate options!" in captured.err
    for bad_key, good_key in key_corrections.items():
        assert f"'{bad_key}' Did you mean '{good_key}'?" in captured.err


def test_options_from_python_not_modified():
    from gaudiexec_examples import examples

    before = dict(examples.options_data)
    load_options(FunctionLoader(FUNCTION_SPEC), ":options_data")
    assert examples.options_data == before


def test_validation_context():
    from gaudiexec_examples.examples import ContextOptions

    options = load_options(FunctionLoader(f"{EXAMPLES}:with_context"), OPTIONS_FN)
    assert options.from_gaudiexec is True
    assert ContextOptions(evt_max=0).from_gaudiexec is False


def test_override_option_class():
    function = FunctionLoader(FUNCTION_SPEC)
    options = load_options(function, OPTIONS_FN, f"{EXAMPLES}:DerivedOptions")
    assert type(options).__name__ == "DerivedOptions"
    with pytest.raises(GaudiExecError, match="should be a subclass"):
        load_options(function, OPTIONS_FN, "pathlib:Path")


def test_dry_run(capfd, monkeypatch):
    monkeypatch.chdir(HERE)
    exit_code = main(["--dry-run"] + GAUDIEXEC_EXAMPLE_ARGS)
    captured = capfd.readouterr()
    assert exit_code == 0, captured
    assert captured.out == ""
    assert "this is a dry-run" in captured.err


def test_dry_run_with_output_unknown(capsys, monkeypatch, tmp_path):
    monkeypatch.chdir(HERE)
    output = tmp_path / "name.cpp"

    with pytest.raises(SystemExit) as excinfo:
        main(["--dry-run", "--export", str(output)] + GAUDIEXEC_EXAMPLE_ARGS)
    assert excinfo.value.code == 2
    captured = capsys.readouterr()
    assert captured.out == ""
    assert "unrecognised export format '.cpp'" in captured.err
    assert not output.exists()


@pytest.mark.parametrize(
    "name",
    ["-", "output.json", "ouput.yaml", "ouput.yml", "ouput.opts"],
)
def test_dry_run_with_output(capfd, monkeypatch, tmp_path, name):
    monkeypatch.chdir(tmp_path)
    exit_code = main(
        ["--dry-run", "--export", name] + [f"{EXAMPLES_FILE}:do_nothing", OPTIONS_FN]
    )
    captured = capfd.readouterr()
    assert exit_code == 0, captured
    if name == "-":
        ouput_text = captured.out
    else:
        assert captured.out == ""
        ouput_text = (tmp_path / name).read_text()
    assert "ApplicationMgr.EvtMax" in ouput_text
    assert "this is a dry-run" in captured.err


@pytest.mark.parametrize(
    "function_spec,options_spec",
    [
        [f"{EXAMPLES}:do_nothing", OPTIONS_FN],
        [f"{EXAMPLES_FILE}:do_nothing", OPTIONS_FN],
        [f"{EXAMPLES}:do_nothing", f"{EXAMPLES}:options_data"],
        [f"{EXAMPLES_FILE}:do_nothing", f"{EXAMPLES_FILE}:options_data"],
        [f"{EXAMPLES}:do_nothing", ":options_data"],
        [f"{EXAMPLES_FILE}:do_nothing", ":options_data"],
    ],
)
def test_valid(function_spec, options_spec):
    proc = run_gaudiexec(function_spec, options_spec)
    assert proc.returncode == 0, proc
    assert SUCCESS_MSG in proc.stdout
    assert proc.stderr == ""
