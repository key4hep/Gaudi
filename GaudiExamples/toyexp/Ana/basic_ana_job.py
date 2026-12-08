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


class AnaOptions(Options):
    """
    Options of the analysis job, validated by ``gaudiexec`` before
    `ana_tracks` is called (unknown keys are rejected).
    """

    # number of events to read from the input file
    evt_max: int
    # number of threads and of events processed at the same time
    threads: int = 4
    slots: int = 4
    input_file: str = "reco_output.root"


def ana_tracks(options: AnaOptions):
    """
    Analyse the first `options.evt_max` events of the output of the
    reconstruction job (`basic_reco_job.py`): count tracks per event and digits
    per track.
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

    files = FileSvc(Config={"input": f"{options.input_file}?mode=read"})

    counter = toyexp.ana.track_counter("track_counter")
    reader = Gaudi.NTuple.GenericReader(
        "reader",
        InputFile="input",
        NTupleName="events",
        ExtraOutputs=[(counter.tracks.type(), counter.tracks.path())],
    )

    # Counters are printed at the end of the job by this service
    sink = Gaudi.Monitoring.MessageSvcSink("MessageSvcSink")

    app = ApplicationMgr(
        TopAlg=[reader, counter],
        EvtSel="NONE",
        EvtMax=options.evt_max,
        EventLoop=event_loop,
        ExtSvc=[whiteboard, sink],
    )
    # FIXME: all configurables must be returned with plain GaudiConfig2,
    # to be rewritten with a high level configuration (gaudi/Gaudi#434)
    return [app, whiteboard, scheduler, event_loop, files, sink, reader, counter]
