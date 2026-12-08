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
"""Run Gaudi applications configured by a Python function.

This is the implementation of the ``gaudiexec`` command::

    gaudiexec my_module:my_function options.yaml

See the Gaudi documentation for the full specification.
"""

__all__ = (
    "GaudiExecError",
    "Options",
    "VALIDATION_CONTEXT",
    "generate_options",
    "main",
)

import sys
from contextlib import nullcontext

from ._console import GaudiExecError

#: Context passed to pydantic when validating options loaded by gaudiexec.
#: Validators can use ``info.context`` to apply behaviour that should only
#: happen when running a job, e.g. reading metadata from the input files.
VALIDATION_CONTEXT = {"gaudiexec": True}


def __getattr__(name):
    # Imported lazily so that running the application (e.g. with
    # python -m Gaudi.Exec.run) doesn't require pydantic
    if name == "Options":
        from .options import Options

        return Options
    if name == "main":
        from .cli import main

        return main
    raise AttributeError(f"module {__name__!r} has no attribute {name!r}")


def generate_options(function, options, extra_args=()) -> dict[str, str]:
    """Call a ``gaudiexec`` function and return the resulting Gaudi options.

    Args:
        function (callable): A callable that will return the Gaudi configuration
        options (Options): An initialised options object
        extra_args (list of str): list of strings to add the the call to ``function``

    Returns:
        dict: The options to pass to ``Gaudi.Application``
    """
    return _generate_options(function, options, extra_args)[0]


def _generate_options(function, options, extra_args=(), with_defaults=False):
    """Implementation of ``generate_options``.

    Returns:
        tuple: The options to run and the options to export, which also
        include the properties set to their default values if
        ``with_defaults`` is true. Both are computed from the same
        configurables.
    """
    from .configurables import collect_configurables, config2opts

    # The context also covers the conversion as it applies ConfigurableUsers
    # and may create further configurables
    context = getattr(options, "gaudiexec_context", None)
    with context() if context else nullcontext():
        # Collect once as the function may return an iterator
        config = collect_configurables(function(options, *extra_args))
        opts = config2opts(config)
        export_opts = config2opts(config, True) if with_defaults else opts

    # Gaudi.Application only accepts ASCII
    if non_ascii := [k for k, v in opts.items() if not (k + v).isascii()]:
        raise GaudiExecError(
            "Options must only contain ASCII characters, found other characters "
            f"in: {', '.join(sorted(non_ascii))}"
        )

    # Ensure that any printout that has been made by the user provided function
    # has been flushed. Without this, non-interactive jobs such as tests end up
    # showing the print out in the middle of the Gaudi application log
    sys.stdout.flush()
    sys.stderr.flush()

    return {**opts, "ApplicationMgr.JobOptionsType": '"NONE"'}, export_opts
