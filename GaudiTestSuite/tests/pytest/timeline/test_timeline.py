# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest
from timeline_base import TimelineBase


class TestTimeline(TimelineBase, GaudiExeTest):
    command = ["gaudirun.py", "../../../options/Timeline.py"]
    reference = "../refs/Timeline.yaml"
    result_file = "myTimeline.csv"
