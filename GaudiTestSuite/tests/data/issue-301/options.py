# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from pathlib import Path

# Test exposing https://gitlab.cern.ch/gaudi/Gaudi/-/issues/301
from Configurables import EventSelector, GaudiPersistency

test_file_path = Path(__file__).parent / "test-file.dst"

GaudiPersistency()
EventSelector(
    Input=[f"DATAFILE='PFN:{test_file_path}' SVC='Gaudi::RootEvtSelector' OPT='READ'"]
)
