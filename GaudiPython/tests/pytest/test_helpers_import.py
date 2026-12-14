# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
"""Load the GaudiPython::Helper struct to check for Cling warnings."""


def test(capfd):
    # Workaround for ROOT-10769
    import warnings

    with warnings.catch_warnings():
        warnings.simplefilter("ignore")
        import cppyy

    cppyy.gbl.GaudiPython.Helper

    stderr = capfd.readouterr().err.strip()
    assert not stderr, "stderr must be empty"
