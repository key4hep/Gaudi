# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from pathlib import Path

from Gaudi.Configuration import configurationDict, importOptions
from GaudiKernel.Configurable import purge


def test(monkeypatch):
    monkeypatch.setenv(
        "JOBOPTSEARCHPATH", str(Path(__file__).parent.parent / "pyjobopts")
    )

    option_file = "test_purge1.py"
    expected = {"AuditorSvc": {"Auditors": ["ChronoAuditor", "AlgTimingAuditor/TIMER"]}}

    importOptions(option_file)
    first = configurationDict()
    assert first == expected

    purge()
    purged = configurationDict()
    assert purged == {}

    importOptions(option_file)
    second = configurationDict()
    assert second == expected
