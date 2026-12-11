# SPDX-FileCopyrightText: 2025 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0

from GaudiTesting import NO_ERROR_MESSAGES, GaudiExeTest


def config():
    from GaudiConfig2 import Configurables as C

    conf = []
    alg = C.Gaudi.TestSuite.UseSvcWithoutInterface("UseSvcWithoutInterface")
    conf.append(alg)

    appMgr = C.ApplicationMgr(
        TopAlg=[alg],
        EvtMax=1,
        EvtSel="NONE",
    )
    conf.append(appMgr)

    msgsvc = C.MessageSvc(Format="% F%25W%S%7W%R%T %0W%M")
    conf.append(msgsvc)

    return conf


class Test(GaudiExeTest):
    command = ["gaudirun.py", f"{__file__}:config"]

    reference = {"messages_count": NO_ERROR_MESSAGES}

    def test_stdout(self, stdout: bytes):
        extracted_lines = [
            line.split(None, 2)
            for line in stdout.splitlines()
            if line.startswith(b"UseSvcWithoutInterface")
            or line.startswith(b"SvcWithoutInterface")
        ]
        expected_lines = [
            [b"UseSvcWithoutInterface", b"INFO", b"initializing..."],
            [b"SvcWithoutInterface", b"INFO", b"initialized"],
            [b"SvcWithoutInterface", b"INFO", b"doing something"],
            [b"UseSvcWithoutInterface", b"INFO", b"initialized"],
        ]
        assert extracted_lines == expected_lines
