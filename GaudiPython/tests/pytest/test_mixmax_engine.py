#####################################################################################
# (c) Copyright 2026 CERN for the benefit of the LHCb and ATLAS collaborations      #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                            #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################


def test(capfd):
    import GaudiPython

    gbl = GaudiPython.gbl
    app = GaudiPython.AppMgr()
    app.service("RndmGenSvc").Engine = "HepRndm::Engine<CLHEP::MixMaxRng>"
    app.initialize()

    app.createSvc("RndmGenSvc")
    engine = app.service("RndmGenSvc", gbl.IRndmGenSvc).engine()
    assert "Generator engine type:CLHEP::MixMaxRng" in capfd.readouterr().out

    def draws(seeds, n=5):
        vec = gbl.std.vector("long")()
        for s in seeds:
            vec.push_back(s)
        assert engine.setSeeds(vec).isSuccess()
        return [engine.rndm() for _ in range(n)]

    first = draws([12, 34, 56, 78])
    # reseeding resets the state, whatever was drawn before
    engine.rndm()
    assert draws([12, 34, 56, 78]) == first
    # a zero-terminated list is the same as the list without the zero
    assert draws([12, 34, 56, 78, 0]) == first
    # a zero inside the list is an ordinary seed: the seeds after it are used
    short = draws([12])
    assert draws([12, 0]) == short
    assert draws([12, 0, 56]) != short
    assert draws([12, 0, 56]) != draws([12, 56])
    assert draws([0, 12]) != short
    # seeds MixMax would ignore are refused
    for bad in ([12, 34, 56, 78, 90], [-12], [2**32], [12, 2**32 + 34]):
        vec = gbl.std.vector("long")()
        for s in bad:
            vec.push_back(s)
        assert engine.setSeeds(vec).isFailure()
    assert draws([2**32 - 1]) != first
    # every one of the four seeds changes the sequence
    for i in range(4):
        seeds = [12, 34, 56, 78]
        seeds[i] += 1
        assert draws(seeds) != first
    # fewer seeds than the Luxury property (3) are accepted
    assert draws([12]) != first
    assert all(0 < x < 1 for x in draws([12], 100))

    app.finalize()
