# SPDX-FileCopyrightText: 2024 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0
from GaudiTesting import GaudiExeTest
from timeline_base import TimelineBase


class TestAsyncTimeline(TimelineBase, GaudiExeTest):
    command = ["gaudirun.py", "../../../options/AsyncTimeline.py"]
    reference = "../refs/AsyncTimeline.yaml"
    result_file = "myAsyncTimeline.csv"
