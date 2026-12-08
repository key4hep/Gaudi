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
"""Run a Gaudi application from a file containing the full set of options.

::

    python -m Gaudi.Exec.run [--app-type TYPE] FILE

``FILE`` contains a mapping of option names to values in the Gaudi options
syntax, as written by ``gaudiexec --export`` (``.json``, ``.yaml`` or
``.yml``). This is used by ``gaudiexec``
to start the application under a debugger or wrapper command and can be used
to rerun a job without regenerating its configuration.
"""

import argparse
import json
import sys
from pathlib import Path

__all__ = ("load_opts", "run_application")


def _release_free_memory():
    """Ask glibc to return the memory freed with the options dictionary.

    Without this the pages stay in the arena and count towards RSS for the
    whole job. Silently does nothing where malloc_trim is unavailable.
    """
    import ctypes

    try:
        ctypes.CDLL(None).malloc_trim(ctypes.c_size_t(0))
    except (OSError, AttributeError):
        pass


def load_opts(path: str | Path) -> dict[str, str]:
    """Load a dictionary of Gaudi options from a file."""
    path = Path(path)
    match path.suffix:
        case ".json":
            opts = json.loads(path.read_bytes())
        case ".yaml" | ".yml":
            import yaml

            opts = yaml.safe_load(path.read_bytes())
        case _:
            raise ValueError(f"Unsupported options file format {path.suffix!r}")
    if not isinstance(opts, dict) or not all(
        isinstance(k, str) and isinstance(v, str) for k, v in opts.items()
    ):
        raise ValueError(f"{path} does not contain a mapping of strings to strings")
    return opts


def run_application(opts: dict[str, str], app_type: str = "Gaudi::Application"):
    """Run a Gaudi application, taking ownership of ``opts``.

    The options dictionary can be hundreds of MB, so it is emptied once the
    application has been created and the memory is returned to the system.
    """
    import Gaudi

    opts["ApplicationMgr.JobOptionsType"] = '"NONE"'
    app = Gaudi.Application(opts, appType=app_type)
    opts.clear()
    _release_free_memory()
    return app.run()


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(
        prog="python -m Gaudi.Exec.run",
        description=__doc__.split("\n\n")[0],
        allow_abbrev=False,
    )
    parser.add_argument("file", help="File containing the options (.json, .yaml)")
    parser.add_argument(
        "--app-type",
        default="Gaudi::Application",
        help="Name of the Gaudi application class to instantiate "
        "(default: %(default)s).",
    )
    args = parser.parse_args(argv)
    try:
        opts = load_opts(args.file)
    except (OSError, ValueError) as e:
        parser.error(str(e))
    return run_application(opts, args.app_type)


if __name__ == "__main__":
    sys.exit(main())
