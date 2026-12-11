# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
def test():
    from GaudiPython import AppMgr

    app = AppMgr(selfoptions={"MessageSvcType": "MessageSvc"})
    prop = app.opts.get(app.name() + ".MessageSvcType")
    assert eval(prop) == "MessageSvc"
