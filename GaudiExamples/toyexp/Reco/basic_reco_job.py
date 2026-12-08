#####################################################################################
# (c) Copyright 2024-2026 CERN for the benefit of the LHCb and ATLAS collaborations #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                            #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################
from Gaudi.Exec import Options


class RecoOptions(Options):
    """
    Options of the reconstruction job, validated by ``gaudiexec`` before
    `reco` is called (unknown keys are rejected).
    """

    # number of events to read from the input file
    evt_max: int
    # number of threads and of events processed at the same time
    threads: int = 4
    slots: int = 4
    input_file: str = "sim_output.root"
    output_file: str = "reco_output.root"


def reco(options: RecoOptions):
    """
    Reconstruct the tracks from the digits of the first `options.evt_max`
    events of `options.input_file`.

    This is a *reduced* reconstruction chain: in a full experiment the same
    step would also include (or be followed by) an event filter (the "trigger")
    that decides which events are worth keeping. Only the digits are read from
    the simulation output: the reconstruction must not use MC truth.

        reader -> tracking -> writer
    """
    from GaudiConfig2.Configurables import (
        ApplicationMgr,
        AvalancheSchedulerSvc,
        FileSvc,
        Gaudi,
        HiveSlimEventLoopMgr,
        HiveWhiteBoard,
        toyexp,
    )

    # Multi-threaded event processing, the default for all jobs of this example:
    # the scheduler runs the algorithms of up to `options.slots` events at the
    # same time, in a pool of `options.threads` threads, respecting the data
    # dependencies. Each event in flight has its own transient event store (the
    # "whiteboard").
    # (`ForceLeaves` allows to register objects creating intermediate directories on demand)
    whiteboard = HiveWhiteBoard(
        "EventDataSvc", EventSlots=options.slots, ForceLeaves=True
    )
    scheduler = AvalancheSchedulerSvc(ThreadPoolSize=options.threads)
    event_loop = HiveSlimEventLoopMgr(SchedulerName=scheduler.name)

    # we read from a file and write to another one
    files = FileSvc(
        Config={
            "input": f"{options.input_file}?mode=read",
            "output": f"{options.output_file}?mode=recreate",
        },
    )

    tracking = toyexp.reco.tracking("tracking")
    # the reader puts the objects stored in the input file in the transient store,
    # in the location `tracking` expects them
    reader = Gaudi.NTuple.GenericReader(
        "reader",
        InputFile="input",
        NTupleName="events",
        ExtraOutputs=[(tracking.digits.type(), tracking.digits.path())],
    )
    writer = Gaudi.NTuple.GenericTTreeWriter(
        "writer",
        OutputFile="output",
        NTupleName="events",
        Inputs=[tracking.tracks.path()],
        FieldTypes=[tracking.tracks.type()],
    )

    algorithms = [reader, tracking, writer]
    # with `EvtSel="NONE"` there is no event selector that tells how many
    # events there are in the input file, so we have to ask for a number
    app = ApplicationMgr(
        TopAlg=algorithms,
        EvtSel="NONE",
        EvtMax=options.evt_max,
        EventLoop=event_loop,
        ExtSvc=[whiteboard],
    )
    # FIXME: all configurables must be returned with plain GaudiConfig2,
    # to be rewritten with a high level configuration (gaudi/Gaudi#434)
    return [app, whiteboard, scheduler, event_loop, files] + algorithms
