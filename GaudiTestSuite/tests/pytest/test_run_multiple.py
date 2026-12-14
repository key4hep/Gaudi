# SPDX-FileCopyrightText: 2022 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
def test_run_multiple_times():
    """Ensure that Gaudi.Application can be reused after deletion"""
    import Gaudi

    app = Gaudi.Application({"ApplicationMgr.JobOptionsType": '"NONE"'})
    app.run()
    del app

    app = Gaudi.Application({"ApplicationMgr.JobOptionsType": '"NONE"'})
    app.run()
    del app
