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
def gen_elastic(nevt, threads=4, slots=4):
    """
    Configure a simple job to generate `nevt` elastic scattering events
    and simulate the detector response (hits and digits).

    The job is a data flow graph: each algorithm declares the data it needs and
    the data it produces, and Gaudi runs them in the order required by the
    dependencies:

        gen_init -> elastic -> hit_maker -> digitizer -> writer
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

    files = FileSvc(
        Config={
            # logical name of the file (used by the writer, see OutputFile below) -> actual file name and open mode
            "output": "sim_output.root?mode=recreate",
        },
    )

    # define the nodes of the data flow graph (the algorithms)
    gen = toyexp.mc.gen.elastic(
        "elastic",
    )
    gen_init = toyexp.mc.gen.init(
        "gen_init",
        Generator=gen.name,
        BaseSeed=1234,
    )
    det = toyexp.mc.det.hit_maker("hit_maker")
    digi = toyexp.mc.digi.digitizer("digitizer")
    # define the edges of the data flow graph: the input of an algorithm is
    # connected to the output (a location in the transient event store) of another
    gen.header = gen_init.header.path()
    det.event = gen.event.path()
    digi.hits = det.hits.path()

    # What to save: the MC truth (header, event, hits) and the raw data (digits).
    # The writer needs the C++ type of each object, to find its dictionary.
    outputs = [gen_init.header, gen.event, det.hits, digi.digits]
    writer = Gaudi.NTuple.GenericTTreeWriter(
        "writer",
        OutputFile="output",
        NTupleName="events",
        Inputs=[obj.path() for obj in outputs],
        FieldTypes=[obj.type() for obj in outputs],
    )

    algorithms = [gen_init, gen, det, digi, writer]

    # application configuration
    app = ApplicationMgr(
        # list of algorithms to execute (the order does not matter, the data flow does)
        TopAlg=algorithms,
        # simulation jobs do not read events from input files
        EvtSel="NONE",
        # number of events to produce
        EvtMax=nevt,
        # use the multi-threaded event loop
        EventLoop=event_loop,
        ExtSvc=[whiteboard],
        # tune the overall verbosity
        # OutputLevel=1,
    )

    # we have to return all objects we configured
    # FIXME: all configurables must be returned with plain GaudiConfig2,
    # to be rewritten with a high level configuration (gaudi/Gaudi#434)
    return [app, whiteboard, scheduler, event_loop, files] + algorithms


def gen_elastic_100():
    return gen_elastic(100)


def gen_elastic_1000():
    return gen_elastic(1000)
