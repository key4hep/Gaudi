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
"""Messages printed by ``gaudiexec``.

All messages go to stderr so that stdout only contains what the application
(or ``--export -``) writes. Colours follow the usual conventions: they are
used only when stderr is a terminal, ``NO_COLOR`` disables them and
``FORCE_COLOR`` forces them.
"""

import os
import sys

__all__ = ("GaudiExecError", "echo", "log_error", "log_info", "log_warn", "style")

_COLOURS = {"red": 31, "green": 32, "yellow": 33}


class GaudiExecError(Exception):
    """An error that is reported to the user without a Python traceback."""


def use_colour(stream=None) -> bool:
    stream = sys.stderr if stream is None else stream
    if os.environ.get("NO_COLOR"):
        return False
    if os.environ.get("FORCE_COLOR"):
        return True
    if os.environ.get("TERM") == "dumb":
        return False
    isatty = getattr(stream, "isatty", None)
    return bool(isatty and isatty())


def style(text: str, colour: str | None = None) -> str:
    """Wrap ``text`` in the ANSI escape sequence for ``colour`` if enabled."""
    if colour is None or not use_colour():
        return text
    return f"\033[{_COLOURS[colour]}m{text}\033[0m"


def echo(message: str = "") -> None:
    print(message, file=sys.stderr)


def log_info(message: str) -> None:
    echo(f"{style('INFO:', 'green')} {message}")


def log_warn(message: str) -> None:
    echo(f"{style('WARN:', 'yellow')} {message}")


def log_error(message: str) -> None:
    echo(f"{style('ERROR:', 'red')} {message}")
