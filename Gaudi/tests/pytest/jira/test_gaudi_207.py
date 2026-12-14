# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
def test():
    "https://its.cern.ch/jira/browse/GAUDI-1179"
    try:
        from Gaudi.Configuration import ApplicationMgr, OutputStream

        ApplicationMgr().OutStream = OutputStream("Test")
    except ValueError:
        return  # success
    assert False, "exception ValueError not raised"
