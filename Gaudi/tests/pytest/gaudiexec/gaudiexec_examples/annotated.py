# SPDX-FileCopyrightText: 2026 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
"""Functions with annotations which can't all be resolved at run time"""

from __future__ import annotations

import functools
from typing import TYPE_CHECKING

from .examples import ExampleOptions, do_nothing

if TYPE_CHECKING:
    from some_module_only_for_type_checking import Result


def uses_type_checking_import(options: ExampleOptions, extra: Result = None) -> Result:
    return do_nothing(options)


def _with_flag(options: ExampleOptions, flag: Result):
    return do_nothing(options)


partial_job = functools.partial(_with_flag, flag=True)


class _CallableJob:
    def __call__(self, options: ExampleOptions) -> Result:
        return do_nothing(options)


callable_job = _CallableJob()


def unresolvable(options: NotDefined):  # noqa: F821
    return do_nothing(options)
