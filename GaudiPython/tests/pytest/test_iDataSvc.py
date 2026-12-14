# SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
# SPDX-License-Identifier: Apache-2.0


def test(capfd):
    import GaudiPython

    DO = GaudiPython.gbl.DataObject

    objects = [DO() for i in range(52)]

    # Once the object is registered the TES will clean it up
    import ROOT

    for i in objects:
        ROOT.SetOwnership(i, False)

    app = GaudiPython.AppMgr()
    tes = app.evtsvc()

    app.start()

    tes.setRoot("Event", objects[51])
    tes["/Event/0"] = objects[50]

    path = "/Event"
    for i in range(5):
        path = f"{path}/{i}"
        for j in range(10):
            p = f"{path}/{j}"
            print("Registering Object at:", p)

            if i % 2 == 0:
                tes[p] = objects[i * 10 + j]
            else:
                tes.registerObject(p, objects[i * 10 + j])

            ret = tes[p]
            print(f"Access of {p} yields {ret}")
            assert ret, f"Access of path: {p}, should not result in nullptr"

    tes.dump()

    stderr = capfd.readouterr().err.strip()
    assert not stderr, "stderr must be empty"
