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
def ana_tracks(nevt, threads=4, slots=4, input_file="reco_output.root"):
    """
    Analyse the first `nevt` events of the output of the reconstruction job
    (`basic_reco_job.py`): count tracks per event and digits per track.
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
    # the scheduler runs the algorithms of up to `slots` events at the same time,
    # in a pool of `threads` threads, respecting the data dependencies. Each
    # event in flight has its own transient event store (the "whiteboard").
    # (`ForceLeaves` allows to register objects creating intermediate directories on demand)
    whiteboard = HiveWhiteBoard("EventDataSvc", EventSlots=slots, ForceLeaves=True)
    scheduler = AvalancheSchedulerSvc(ThreadPoolSize=threads)
    event_loop = HiveSlimEventLoopMgr(SchedulerName=scheduler.name)

    files = FileSvc(Config={"input": f"{input_file}?mode=read"})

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
        EvtMax=nevt,
        EventLoop=event_loop,
        ExtSvc=[whiteboard, sink],
    )
    # FIXME: all configurables must be returned with plain GaudiConfig2,
    # to be rewritten with a high level configuration (gaudi/Gaudi#434)
    return [app, whiteboard, scheduler, event_loop, files, sink, reader, counter]


def ana_tracks_100():
    return ana_tracks(100)


def ana_tracks_1000():
    return ana_tracks(1000)
