#####################################################################################
# (c) Copyright 2026      CERN for the benefit of the LHCb and ATLAS collaborations #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                            #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################
import sys

from GaudiConfig2 import Configurables as C
from GaudiTesting import GaudiExeTest


def _config(*, use_parent):
    ts = C.Gaudi.TestSuite
    producer = ts.THDataProducer("IntProducer")
    float_producer = ts.THDataProducer2(
        "FloatProducer", OutputLocation="/Event/ConfiguredFloat"
    )
    owner = ts.THDataConsumer("Owner")
    if use_parent:
        tool = ts.FloatTool("Local", parent=owner, Input="/Event/ConfiguredFloat")
    else:
        tool = ts.FloatTool("Owner.Local", Input="/Event/ConfiguredFloat")
    assert tool.name == "Owner.Local"
    owner.FloatTool = tool
    assert owner.FloatTool is tool
    app = C.ApplicationMgr(
        EvtSel="NONE",
        EvtMax=1,
        TopAlg=[c.getFullJobOptName() for c in (producer, float_producer, owner)],
    )
    return [app, producer, float_producer, owner, tool]


def config():
    return _config(use_parent=False)


def config_with_parent():
    return _config(use_parent=True)


class _PrivateToolTest(GaudiExeTest):
    def test_stdout(self, stdout):
        assert b"and 7 from FloatTool are matching" in stdout


class TestQualifiedPrivateTool(_PrivateToolTest):
    command = ["gaudirun.py", f"{__file__}:config"]


class TestPrivateToolWithParent(_PrivateToolTest):
    command = ["gaudirun.py", f"{__file__}:config_with_parent"]


class TestPrivateToolWithoutGaudiRun(_PrivateToolTest):
    command = [sys.executable, __file__]


if __name__ == "__main__":
    from GaudiConfig2 import Configurable, all_options, mergeConfigs

    from Gaudi import Application

    Configurable.instances = mergeConfigs(config())
    options = all_options()
    options["ApplicationMgr.JobOptionsType"] = '"NONE"'
    raise SystemExit(Application.create("Gaudi::Application", options).run())
