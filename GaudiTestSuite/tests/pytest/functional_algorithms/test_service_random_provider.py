#####################################################################################
# (c) Copyright 2026 CERN for the benefit of the LHCb and ATLAS collaborations         #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                            #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################
import re

from GaudiTesting import GaudiExeTest


def config(threads=64, slots=128, thread_local=False):
    from GaudiConfig2 import Configurables as C

    from Gaudi.Configuration import WARNING

    board = C.HiveWhiteBoard("EventDataSvc", EventSlots=slots)
    scheduler = C.AvalancheSchedulerSvc(ThreadPoolSize=threads, OutputLevel=WARNING)
    loop = C.HiveSlimEventLoopMgr(SchedulerName=scheduler.name)
    pool = C.AlgResourcePool()
    producer = C.Gaudi.TestSuite.IntDataProducer(
        "RandomInput",
        OutputLocation="/Event/RandomInput",
        Value=42,
        OutputLevel=WARNING,
    )
    mixed = C.Gaudi.TestSuite.Providers.ConfiguredRandomConsumer(
        "ConfiguredRandom", PoissonMean=2.0, GaussMean=1.2, GaussWidth=0.1
    )
    sink = C.Gaudi.Histograming.Sink.Root(FileName="random_histograms.root")
    consumer_type = (
        C.Gaudi.TestSuite.Providers.ThreadLocalRandomConsumer
        if thread_local
        else C.Gaudi.TestSuite.Providers.RandomServiceConsumer
    )
    random_consumers = [
        consumer_type("ServiceRandom"),
        consumer_type("OtherRandom", OtherLowerBound=-3.0, OtherUpperBound=-1.0),
    ]
    app = C.ApplicationMgr(
        TopAlg=[producer, mixed, *random_consumers],
        EvtSel="NONE",
        EvtMax=2048,
        EventLoop=loop.toStringProperty(),
        ExtSvc=[board, pool, sink],
        HistogramPersistency="NONE",
    )
    return [
        app,
        board,
        scheduler,
        loop,
        pool,
        producer,
        mixed,
        sink,
        *random_consumers,
    ]


def pool_checks():
    from GaudiConfig2 import Configurables as C

    checks = C.Gaudi.TestSuite.Providers.RandomPoolChecks("RandomPoolChecks")
    # Explicit service override; the colliding-name counterpart uses the default.
    locked = C.RndmGenSvc(
        f"FunctionalRandom.{b'RandomPoolChecksA'.hex()}.{b'B.C'.hex()}.Instance0",
        ThreadSafe=True,
    )
    app = C.ApplicationMgr(TopAlg=[checks], EvtSel="NONE", EvtMax=0)
    return [app, checks, locked]


class TestRandomPoolChecks(GaudiExeTest):
    command = ["gaudirun.py", f"{__file__}:pool_checks"]


def classic():
    from GaudiConfig2 import Configurables as C

    consumer = C.Gaudi.TestSuite.Providers.RandomServiceConsumer("ClassicRandom")
    return [C.ApplicationMgr(TopAlg=[consumer], EvtSel="NONE", EvtMax=2048), consumer]


class TestRandomWithoutWhiteboard(GaudiExeTest):
    command = ["gaudirun.py", f"{__file__}:classic"]

    def test_events(self, stdout):
        assert re.search(
            r"ClassicRandom\s+INFO Service RNG events checked: 2048", stdout.decode()
        )


def serial():
    return config(threads=1, slots=1)


def thread_local():
    return config(thread_local=True)


def thread_local_serial():
    return config(threads=1, slots=1, thread_local=True)


def no_rng():
    from GaudiConfig2 import Configurables as C

    consumer = C.Gaudi.TestSuite.Providers.EmptyRandomConsumer("NoRandomInputs")
    return [C.ApplicationMgr(TopAlg=[consumer], EvtSel="NONE", EvtMax=1), consumer]


class TestNoRandomInputs(GaudiExeTest):
    command = ["gaudirun.py", f"{__file__}:no_rng"]


class TestServiceRandomProvider(GaudiExeTest):
    command = ["gaudirun.py", f"{__file__}:config"]

    def test_service_rng_events(self, stdout):
        for name in ("ServiceRandom", "OtherRandom"):
            assert re.search(
                rf"{name}\s+INFO Service RNG events checked: 2048", stdout.decode()
            )

    def test_concurrent_execution(self, stdout, record_property):
        peaks = re.findall(r"Peak concurrent RNG invocations: (\d+)", stdout.decode())
        record_property("peak_concurrency", peaks)
        assert len(peaks) == 2
        assert all(int(peak) > 1 for peak in peaks)

    def test_mixed_rng_events(self, stdout):
        assert re.search(
            r"ConfiguredRandom\s+INFO Mixed RNG events checked: 2048", stdout.decode()
        )

    def test_histos(self, cwd):
        import ROOT

        with ROOT.TFile.Open(str(cwd / "random_histograms.root")) as output:
            for name in ("FlatHisto", "PoissonHisto", "GaussHisto", "ExpHisto"):
                histogram = output.Get(f"ConfiguredRandom/{name}")
                assert histogram
                assert histogram.GetEntries() == 2048 * 17
                if name == "PoissonHisto":
                    assert abs(histogram.GetMean() - 2.0) < 0.05
                if name == "GaussHisto":
                    assert abs(histogram.GetMean() - 1.2) < 0.02
                    assert abs(histogram.GetStdDev() - 0.1) < 0.02
                assert histogram.Integral(0, histogram.GetNbinsX() + 1) == 2048 * 17


class TestServiceRandomProviderSerial(TestServiceRandomProvider):
    command = ["gaudirun.py", f"{__file__}:serial"]

    def test_concurrent_execution(self, stdout, record_property):
        peaks = re.findall(r"Peak concurrent RNG invocations: (\d+)", stdout.decode())
        record_property("peak_concurrency", peaks)
        assert peaks == ["1", "1"]


class TestThreadLocalRandomProvider(TestServiceRandomProvider):
    command = ["gaudirun.py", f"{__file__}:thread_local"]


class TestThreadLocalRandomProviderSerial(TestServiceRandomProviderSerial):
    command = ["gaudirun.py", f"{__file__}:thread_local_serial"]
