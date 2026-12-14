# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
import re

from GaudiTesting import GaudiExeTest


class TestAlgContextSvcWarning(GaudiExeTest):
    "https://its.cern.ch/jira/browse/GAUDI-155"

    command = ["Gaudi.exe"]

    options = """
    AuditorSvc.Auditors += { 'AlgContextAuditor' } ;
    ApplicationMgr.ExtSvc += { 'AuditorSvc','AlgContextSvc' } ;
    ApplicationMgr.AuditServices = true ;

    ApplicationMgr.EvtMax    = 1;   // events to be processed (default is 10)
    ApplicationMgr.EvtSel   = 'NONE'; // do not use any event input
    """

    def test_stdout(self, stdout):
        assert not re.search(
            rb"AlgContextSvc.*WARNING.*NULL", stdout
        ), "warning in AlgContextSvc for NULL pointer"
