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
"""Command line interface of ``gaudiexec``."""

import argparse
import atexit
import json
import os
import pickle
import shlex
import signal
import subprocess
import sys
import tempfile
import traceback
from bdb import BdbQuit

from ._console import GaudiExecError, log_error, log_info, log_warn
from .configurables import EXPORT_FORMATS, do_export

__all__ = ("main",)


DESCRIPTION = """\
Run a Gaudi application configured by a Python function.

FUNCTION is called with an instance of the options class declared by the type
hint of its first argument, populated from OPTIONS, followed by any extra ARGS.
It returns the configurables to pass to the application.
"""

EPILOG = """\
gaudiexec options must be given before FUNCTION. Everything after OPTIONS is
passed verbatim to FUNCTION, including arguments that start with '-'.

OPTIONS is a YAML/JSON file or a Python variable given as 'module:name',
'path/to/file.py:name' or ':name' (a variable in the module containing
FUNCTION).
"""


def _build_parser(prog: str = "gaudiexec") -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(
        prog=prog,
        description=DESCRIPTION,
        epilog=EPILOG,
        formatter_class=argparse.RawDescriptionHelpFormatter,
        allow_abbrev=False,
    )
    parser.add_argument(
        "function",
        metavar="FUNCTION",
        help="Function to call with the options that will return the "
        "configuration, given as 'module:function' or 'path/to/file.py:function'.",
    )
    parser.add_argument(
        "options",
        metavar="OPTIONS",
        help="Data to populate the options object with, for example 'options.yaml'.",
    )
    parser.add_argument(
        "extra_args",
        metavar="ARGS",
        nargs="*",
        help="Extra arguments passed verbatim to FUNCTION.",
    )
    parser.add_argument(
        "--dry-run",
        action="store_true",
        help="Do not run the application, just generate the configuration.",
    )
    parser.add_argument(
        "--export",
        metavar="FILE",
        help="Write a file containing the full options, the format is chosen "
        f"from the extension ({', '.join(sorted(EXPORT_FORMATS))}). "
        'Use "-" to write .opts to stdout.',
    )
    parser.add_argument(
        "--with-defaults",
        action="store_true",
        help="Include options set to default values (for use with --export).",
    )
    parser.add_argument(
        "--override-option-class",
        metavar="SPEC",
        help="Override the options class specified in the function signature, "
        "given in the form 'my_module:ClassName'.",
    )
    parser.add_argument(
        "--app-type",
        default="Gaudi::Application",
        help="Name of the Gaudi application class to instantiate "
        "(default: %(default)s).",
    )
    debugging = parser.add_mutually_exclusive_group()
    debugging.add_argument(
        "--gdb",
        action="store_true",
        help="Run the application under gdb. The configuration is generated "
        "before gdb is started so it does not slow down the configuration.",
    )
    debugging.add_argument(
        "--wrap",
        metavar="COMMAND",
        help="Run the application with COMMAND as a prefix, for example "
        "--wrap='valgrind --tool=memcheck' or --wrap='env LD_PRELOAD=...'. "
        "The configuration is generated before COMMAND is started.",
    )
    return parser


def parse_args(
    argv: list[str], *, prog: str = "gaudiexec", warn_misplaced_options: bool = True
) -> argparse.Namespace:
    """Parse the gaudiexec command line.

    gaudiexec's own options must come before FUNCTION and everything after
    OPTIONS is passed to the function without interpretation. The split is
    done here rather than with argparse as argparse cannot express this and
    its handling of "--" differs between Python versions.
    """
    parser = _build_parser(prog)
    takes_value = {
        option
        for action in parser._actions
        if action.option_strings and action.nargs != 0
        for option in action.option_strings
    }
    flags, positional = argv, []
    i = 0
    while i < len(argv):
        arg = argv[i]
        if arg == "--":
            flags, positional = argv[:i], argv[i + 1 :]
            break
        if arg == "-" or not arg.startswith("-"):
            flags, positional = argv[:i], argv[i:]
            break
        i += 2 if arg in takes_value else 1

    # "--" ensures FUNCTION and OPTIONS are never interpreted as options
    args = parser.parse_args(flags + ["--"] + positional[:2])
    args.extra_args = positional[2:]
    options = {o for a in parser._actions for o in a.option_strings}
    for arg in args.extra_args if warn_misplaced_options else []:
        if arg.split("=", 1)[0] in options - {"-h", "--help"}:
            log_warn(
                f"{arg!r} is passed to the function, {prog} options must be "
                "given before FUNCTION"
            )

    if args.export and args.export != "-":
        # Files without an extension are written in the .opts format
        ext = os.path.splitext(args.export)[1] or ".opts"
        if ext not in EXPORT_FORMATS:
            parser.error(
                f"unrecognised export format {ext!r} for {args.export!r}, "
                f"known formats are {', '.join(sorted(EXPORT_FORMATS))}"
            )
        parent = os.path.dirname(os.path.abspath(args.export))
        if not os.path.isdir(parent):
            parser.error(f"the directory for --export {args.export!r} does not exist")
    if args.with_defaults and not args.export:
        log_warn("--with-defaults has no effect without --export")
    if args.wrap is not None:
        try:
            args.wrap = shlex.split(args.wrap)
        except ValueError as e:
            parser.error(f"invalid --wrap command {args.wrap!r}: {e}")
        if not args.wrap:
            parser.error("--wrap requires a command")
    return args


def _generate(args: argparse.Namespace):
    """Generate the options, returns None for a dry-run."""
    from . import _generate_options
    from .loading import FunctionLoader, load_options

    try:
        function = FunctionLoader(args.function)
        options = load_options(function, args.options, args.override_option_class)
        opts, export_opts = _generate_options(
            function,
            options,
            args.extra_args,
            with_defaults=bool(args.export and args.with_defaults),
        )
    except GaudiExecError as e:
        log_error(str(e))
        sys.exit(1)
    if args.export:
        _export(args.export, export_opts)
    if args.dry_run:
        log_info("Not starting the application as this is a dry-run.")
        return None
    return opts


def _export(path: str, opts: dict[str, str]):
    """Write the options to a file, or to stdout as .opts for "-"."""
    log_info(f"Writing configuration to {path}")
    data = do_export(os.path.splitext(path)[1] or ".opts", opts)
    if path == "-":
        sys.stdout.flush()
        sys.stdout.buffer.write(data)
        sys.stdout.flush()
    else:
        with open(path, "wb") as fh:
            fh.write(data)


def _set_parent_death_signal(parent_pid: int):
    """Ask the kernel to terminate this process if its parent exits (Linux only)."""
    import ctypes

    PR_SET_PDEATHSIG = 1
    try:
        ctypes.CDLL(None).prctl(PR_SET_PDEATHSIG, signal.SIGTERM)
    except (OSError, AttributeError):
        pass
    # The parent may have exited before the signal was requested
    if os.getppid() != parent_pid:
        os._exit(128 + signal.SIGTERM)


def _flush_c_stdio():
    """Flush output buffered by C/C++ code, which os._exit would discard."""
    import ctypes

    try:
        ctypes.CDLL(None).fflush(None)
    except (OSError, AttributeError):
        pass


def _child_exit_code(e: SystemExit) -> int:
    if e.code is None:
        return 0
    if isinstance(e.code, int):
        return e.code
    print(e.code, file=sys.stderr)
    return 1


def _generate_in_child(args: argparse.Namespace):
    """Generate the options in a forked child process.

    Doing this means the memory allocated while generating the configuration
    is released when the child exits, which significantly reduces the memory
    usage of the event loop. ``os.fork`` is used directly rather than
    ``multiprocessing`` so that the child keeps stdin (allowing ``pdb`` to be
    used) and so the behaviour doesn't depend on the default start method.

    Returns:
        tuple: The exit code of the child and the result of ``_generate``
    """
    read_fd, write_fd = os.pipe()
    sys.stdout.flush()
    sys.stderr.flush()
    _flush_c_stdio()
    parent_pid = os.getpid()
    pid = os.fork()
    if pid == 0:
        os.close(read_fd)
        # Only run the atexit handlers registered by the configuration
        atexit._clear()
        if logging := sys.modules.get("logging"):
            atexit.register(logging.shutdown)
        code = 1
        try:
            _set_parent_death_signal(parent_pid)
            result = _generate(args)
            with os.fdopen(write_fd, "wb") as fh:
                pickle.dump(result, fh, protocol=pickle.HIGHEST_PROTOCOL)
            code = 0
        except SystemExit as e:
            code = _child_exit_code(e)
        except KeyboardInterrupt:
            code = 128 + signal.SIGINT
        except BdbQuit:
            pass
        except BaseException:
            traceback.print_exc()
        finally:
            try:
                # Behave like a normal interpreter exit (e.g. flushing files
                # and logging handlers) but without running Python's
                # finalisation of objects inherited from the parent
                atexit._run_exitfuncs()
                sys.stdout.flush()
                sys.stderr.flush()
                _flush_c_stdio()
            finally:
                os._exit(code)

    os.close(write_fd)
    # Ctrl-C is delivered to the whole process group, leave it to the child
    previous_handler = signal.signal(signal.SIGINT, signal.SIG_IGN)
    try:
        with os.fdopen(read_fd, "rb") as fh:
            data = fh.read()
        _, status = os.waitpid(pid, 0)
    finally:
        signal.signal(signal.SIGINT, previous_handler)
    code = os.waitstatus_to_exitcode(status)
    if code < 0:
        # Use the shell convention for processes terminated by a signal
        log_error(f"Generating the configuration was terminated by signal {-code}")
        code = 128 - code
    if code != 0 or not data:
        # Nothing is sent if the function called sys.exit(0)
        return code, None
    return 0, pickle.loads(data)


def main(
    argv: list[str] | None = None,
    *,
    prog: str = "gaudiexec",
    warn_misplaced_options: bool = True,
) -> int:
    """Run gaudiexec and return its exit status.

    Args:
        argv: The command line arguments (default: ``sys.argv[1:]``).
        prog: The program name used in messages.
        warn_misplaced_options: Warn if an argument passed to the function
            looks like an option of gaudiexec.
    """
    args = parse_args(
        sys.argv[1:] if argv is None else argv,
        prog=prog,
        warn_misplaced_options=warn_misplaced_options,
    )

    code, result = _generate_in_child(args)
    if code != 0:
        return code

    # Check if this was a dry-run
    if result is None:
        return 0

    if args.gdb or args.wrap:
        return _run_wrapped(result, args)

    from .run import run_application

    return run_application(result, args.app_type)


def _run_wrapped(opts: dict[str, str], args: argparse.Namespace) -> int:
    """Run the application in a new process started by a debugger or wrapper.

    The options are passed to ``python -m Gaudi.Exec.run`` using a temporary
    file which is removed once the command exits. This means the debugger is
    only used for the application itself and that it can be restarted (e.g.
    with ``run`` in gdb) without regenerating the configuration.
    """
    with tempfile.TemporaryDirectory(prefix="gaudiexec-") as tmpdir:
        opts_path = os.path.join(tmpdir, "options.json")
        with open(opts_path, "w") as fh:
            json.dump(opts, fh)
        opts.clear()

        # -P avoids modules in the current directory shadowing the real ones
        cmd = [sys.executable, "-P", "-m", "Gaudi.Exec.run"]
        cmd += ["--app-type", args.app_type, opts_path]
        if args.gdb:
            cmd = ["gdb", "-q", "--return-child-result", "--args"] + cmd
            log_info("Starting gdb, use 'run' to start the application")
        else:
            cmd = args.wrap + cmd
        sys.stdout.flush()
        sys.stderr.flush()

        # Leave Ctrl-C to the debugger or application. If gaudiexec is
        # terminated, stop the command and remove the temporary directory.
        # Ctrl-C is delivered to the whole process group so it is left to the
        # command. A handler is used rather than SIG_IGN as an ignored signal
        # would stay ignored in the command.
        previous_sigint = signal.signal(signal.SIGINT, _ignore_signal)
        previous_sigterm = signal.getsignal(signal.SIGTERM)
        try:
            try:
                proc = subprocess.Popen(cmd)
            except OSError as e:
                log_error(f"Failed to start {cmd[0]!r}: {e.strerror}")
                # Use the shell conventions for commands which are not found
                # or cannot be executed
                return 127 if isinstance(e, FileNotFoundError) else 126
            # Forward SIGTERM so the command can shut down cleanly (e.g. to let
            # valgrind write its report) and wait for it before cleaning up
            signal.signal(signal.SIGTERM, lambda signum, _: proc.send_signal(signum))
            code = proc.wait()
        finally:
            signal.signal(signal.SIGINT, previous_sigint)
            signal.signal(signal.SIGTERM, previous_sigterm)
    return 128 - code if code < 0 else code


def _ignore_signal(signum, frame):
    pass
