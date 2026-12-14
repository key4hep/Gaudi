#! /usr/bin/env python3
# SPDX-FileCopyrightText: 2020 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
"""
A dummy python module.
"""


def foo(x):
    """
    A dummy function to test doctest tests.

    >>> foo(1)
    2
    >>> foo(5)
    6
    """
    return x + 1


def main():
    """
    A dummy main function.
    """
    print("I'm a dummy main function.")


if __name__ == "__main__":
    main()
