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
"""Loading of the function and options given to ``gaudiexec``.

``FunctionLoader``
------------------

Wrapper class which takes a function spec of the form ``module.name:callable``
or ``path/to/file.py:callable``. If the module or the function raises an
exception, the frames of ``gaudiexec`` are removed from the traceback.

``load_options``
----------------

Converts a YAML/JSON file or a Python variable into an instance of the options
class declared by the function.
"""

import difflib
import functools
import importlib
import inspect
import json
import os
import sys
import traceback
from bdb import BdbQuit
from collections.abc import Callable, Mapping
from importlib import import_module
from importlib.util import module_from_spec, spec_from_file_location
from pathlib import Path
from types import ModuleType

import pydantic
import yaml

from . import VALIDATION_CONTEXT
from ._console import GaudiExecError, echo, log_error, style

__all__ = ("FunctionLoader", "load_options")


class FunctionLoader:
    """Class for parsing the function spec argument to gaudiexec"""

    def __init__(self, spec: str):
        self.spec = spec
        try:
            self.module_name, self.func_name = spec.split(":", 1)
        except ValueError:
            raise GaudiExecError(
                f"Invalid specification {spec!r}, expected MODULE:NAME, "
                f"e.g. '{spec}:NAME'"
            ) from None

        try:
            module = self.__load_module()
        except GaudiExecError:
            raise
        except Exception as e:
            if isinstance(e, ModuleNotFoundError) and Path(self.module_name).is_file():
                raise GaudiExecError(
                    f"No module named {e.name!r}: {self.module_name!r} is a file, "
                    "but only files ending with '.py' are loaded as files"
                ) from None
            if isinstance(e, ModuleNotFoundError) and _is_module_or_parent(
                e.name, self.module_name
            ):
                if self.module_name.endswith(".py"):
                    raise GaudiExecError(
                        f"{self.module_name!r} is neither an existing file nor an "
                        "importable module"
                    ) from None
                raise GaudiExecError(f"No module named {e.name!r}") from None
            _raise_user_exception(e, f"import {self.module_name!r}")

        try:
            self._function = getattr(module, self.func_name)
        except AttributeError:
            module_spec = self.spec.split(":", 1)[0]
            message = f"{module_spec!r} has no attribute {self.func_name!r}"
            candidates = [
                name
                for name, value in vars(module).items()
                if not name.startswith("_") and not inspect.ismodule(value)
            ]
            matches = difflib.get_close_matches(self.func_name, candidates, cutoff=0.75)
            if len(matches) == 1:
                message += f", did you mean {matches[0]!r}?"
            elif matches:
                message += f", did you mean one of {', '.join(map(repr, matches))}?"
            raise GaudiExecError(message) from None

    def __load_module(self) -> ModuleType:
        # Make sys.path behave the same way as "python my_script.py" or
        # "python -m my_module". The change is deliberately kept after loading
        # as the function may import other modules lazily.
        if self.module_name.endswith(".py"):
            module_path = Path(self.module_name).resolve()
            if module_path.is_file():
                self.module_name = module_path.with_suffix("").name
                _prepend_sys_path(str(module_path.parent))
                # Reuse the module if it was already loaded from the same file,
                # e.g. when options are given as ":name" or "file.py:name"
                existing = sys.modules.get(self.module_name)
                existing_file = getattr(existing, "__file__", None)
                if existing_file and Path(existing_file).resolve() == (
                    module_path.resolve()
                ):
                    return existing
                spec = spec_from_file_location(self.module_name, module_path)
                module = module_from_spec(spec)
                sys.modules[self.module_name] = module
                try:
                    spec.loader.exec_module(module)
                except BaseException:
                    if existing is None:
                        del sys.modules[self.module_name]
                    else:
                        sys.modules[self.module_name] = existing
                    raise
                return module
        _prepend_sys_path(os.getcwd())
        return import_module(self.module_name)

    def __call__(self, options, *extra_args: str):
        """Run the user provided function"""
        try:
            return self._function(options, *extra_args)
        except Exception as e:
            args = ", ".join(["options"] + [repr(x) for x in extra_args])
            action_msg = "call " + style(f"{self.spec}({args})", "green")
            _raise_user_exception(e, action_msg)

    @property
    def function(self) -> Callable:
        return self._function

    @property
    def OptionsClass(self) -> type[pydantic.BaseModel]:
        """Return the Options class used by the function"""
        valid_types = (
            inspect.Parameter.POSITIONAL_ONLY,
            inspect.Parameter.POSITIONAL_OR_KEYWORD,
        )
        try:
            parameters = _signature(self._function).parameters
        except (TypeError, ValueError) as e:
            raise GaudiExecError(f"Failed to inspect {self.spec}: {e}") from None
        positional = [p for p in parameters.values() if p.kind in valid_types]
        if len(positional) == 0:
            raise GaudiExecError(
                f"{self.spec} must accept one or more positional argument(s)"
            )
        options_arg = positional[0].name
        annotation = positional[0].annotation
        if annotation is inspect.Parameter.empty:
            name = getattr(self._function, "__name__", self.func_name)
            others = ", ..." if len(parameters) > 1 else ""
            raise GaudiExecError(
                f"{_source_location(self._function)}the first parameter of "
                f"{name} ({options_arg!r}) has no type hint.\n"
                "gaudiexec takes the options class from it, e.g.\n"
                f"    def {name}({options_arg}: MyOptions{others}):\n"
                "where MyOptions is your application's options class."
            )
        # Only the options hint is resolved so that other annotations may
        # refer to names which are only available when type checking
        # Python 3.14 returns unresolved annotations as ForwardRef objects
        annotation = getattr(annotation, "__forward_arg__", annotation)
        if isinstance(annotation, str):
            try:
                annotation = eval(annotation, _function_globals(self._function))
            except Exception as e:
                raise GaudiExecError(
                    f"Failed to resolve the options type hint {annotation!r} of "
                    f"{self.spec}: {e}"
                ) from None
        type_hints = {options_arg: annotation}
        OptionsClass = type_hints[options_arg]
        if not (
            isinstance(OptionsClass, type)
            and issubclass(OptionsClass, pydantic.BaseModel)
        ):
            raise GaudiExecError(
                f"The options type hint of {self.spec} ({OptionsClass!r}) must "
                "be a pydantic model"
            )
        return OptionsClass


def load_options(
    function: FunctionLoader,
    options_spec: str,
    options_class: str | None = None,
):
    """Convert an options source to an options object.

    The source can be a YAML (``.yaml``/``.yml``) or JSON (``.json``) file, a
    Python variable given as ``module:name`` or ``path/to/file.py:name``, or
    ``:name`` to use a variable from the module containing the function.
    """
    options = _load_options_source(function, options_spec)

    if options_class:
        options_class = FunctionLoader(options_class)._function
        if not (
            isinstance(options_class, type)
            and issubclass(options_class, function.OptionsClass)
        ):
            raise GaudiExecError(
                f"Override options class {options_class!r} should be a subclass "
                f"of {function.OptionsClass!r}"
            )
    else:
        options_class = function.OptionsClass

    try:
        return options_class.model_validate(options, context=dict(VALIDATION_CONTEXT))
    except pydantic.ValidationError as e:
        errors = e.errors()
        log_error(f"Failed to validate options! Found {len(errors)} errors:")
        properties = options_class.model_fields
        for error in errors:
            extra_msg = ""
            if error["type"] == "extra_forbidden" and len(error["loc"]) == 1:
                suggestions = difflib.get_close_matches(
                    str(error["loc"][0]), properties, n=1
                )
                if suggestions:
                    extra_msg = style(f"Did you mean {suggestions[0]!r}?", "green")
            if error["loc"]:
                locs = ", ".join(map(repr, error["loc"]))
                echo(f" * {style(error['msg'], 'red')}: {locs} {extra_msg}")
            else:
                echo(f" * {error['msg']}")
        raise GaudiExecError("Failed to validate options") from None


def _load_options_source(function: FunctionLoader, source: str) -> dict:
    if source.endswith((".yaml", ".yml", ".json")):
        path = Path(source)
        if not path.is_file():
            raise GaudiExecError(f"Options file {source} does not exist.")
        if source.endswith(".json"):
            data = json.loads(path.read_bytes())
        else:
            data = yaml.safe_load(path.read_bytes())
    elif ":" in source:
        if source.startswith(":"):
            source = function.spec.split(":", 1)[0] + source
        data = FunctionLoader(source)._function
    else:
        raise GaudiExecError(
            f"Unrecognised options source {source!r}, expected a YAML/JSON "
            "file or a Python variable in the form 'module:name'"
        )
    if not isinstance(data, Mapping):
        raise GaudiExecError(f"{source} should contain a mapping but got {data!r}")
    return dict(data)


def _signature(function) -> inspect.Signature:
    if sys.version_info >= (3, 14):
        import annotationlib

        # Don't fail on annotations which can't be evaluated
        return inspect.signature(
            function, annotation_format=annotationlib.Format.FORWARDREF
        )
    return inspect.signature(function)


def _function_globals(function) -> dict:
    """Return the globals used to resolve the annotations of a callable"""
    function = inspect.unwrap(function)
    while isinstance(function, functools.partial):
        function = inspect.unwrap(function.func)
    if not inspect.isfunction(function) and not inspect.ismethod(function):
        function = getattr(type(function), "__call__", function)
    return getattr(inspect.unwrap(function), "__globals__", {})


def _is_module_or_parent(name: str | None, module_name: str) -> bool:
    """Whether a missing module is ``module_name`` or one of its packages.

    This distinguishes a module which cannot be found from one which fails
    to import one of its own dependencies.
    """
    return bool(name) and (module_name == name or module_name.startswith(f"{name}."))


def _prepend_sys_path(path: str):
    if path in sys.path:
        sys.path.remove(path)
    sys.path.insert(0, path)


def _source_location(function: Callable) -> str:
    """Return "file:line: " for a function, or "" if it is unknown."""
    try:
        source_file = inspect.getsourcefile(function)
        _, lineno = inspect.getsourcelines(function)
    except (OSError, TypeError):
        return ""
    return f"{source_file}:{lineno}: " if source_file else ""


def _raise_user_exception(e, action_msg):
    if isinstance(e, BdbQuit):
        raise

    # Only show the frames from the first one which isn't part of gaudiexec or
    # of the import machinery, i.e. starting with the user's code
    tb = sys.exc_info()[2]
    filenames = [frame.f_code.co_filename for frame, _ in traceback.walk_tb(tb)]
    internal = 0
    while internal < len(filenames) and _is_internal_frame(filenames[internal]):
        internal += 1
    limit = internal - len(filenames) if internal < len(filenames) else None
    traceback.print_exception(*sys.exc_info(), limit=limit)

    raise GaudiExecError(
        f"Failed to {action_msg}, see above for more information."
    ) from None


def _is_internal_frame(filename: str) -> bool:
    return filename.startswith("<frozen importlib") or os.path.dirname(filename) in (
        os.path.dirname(__file__),
        os.path.dirname(importlib.__file__),
    )
