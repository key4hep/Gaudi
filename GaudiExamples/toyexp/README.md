# toyexp: Toy Experiment Example


This folder contains examples about how to use Gaudi to develop the software
of a (fictional) HEP experiment.

The example is split in independent CMake projects, the way a real experiment
would organize its software stack on top of Gaudi:

| Project      | Content                                                                 |
|--------------|-------------------------------------------------------------------------|
| `Core` | experiment specific concepts: the event model (`toyexp_em`, MC truth, raw data and reconstructed objects) with its ROOT dictionary, and the detector geometry (`toyexp_geom`) |
| `Sim`  | simulation application: event generator, detector simulation and digitization |
| `Reco` | reconstruction application: finds tracks in the digits |
| `Ana`  | analysis application: counts the reconstructed tracks |

Each project can be built standalone (using `find_package(Gaudi)`) or as part
of the Gaudi build itself, when configured with `-DGAUDI_BUILD_EXAMPLES=ON`
(or `-DBUILD_TESTING=ON`).

### Running the chain

After building Gaudi (and with the build environment set up, e.g. via
`pixi run`), run the three steps one after the other, each reading the output
of the previous one:

```sh
cd GaudiExamples/toyexp
gaudiexec Sim/basic_sim_job.py:gen_elastic options/1000_events.yaml   # -> sim_output.root
gaudiexec Reco/basic_reco_job.py:reco options/1000_events.yaml        # -> reco_output.root
gaudiexec Ana/basic_ana_job.py:ana_tracks options/1000_events.yaml    # prints counters
```

Each job is a function taking an options object (`SimOptions`, `RecoOptions`,
`AnaOptions`, declared next to the function), built by `gaudiexec` from the
YAML file. The same file can be used for the three steps; other options
(`threads`, `slots`, file names) can be added to it to override the defaults.

The files are written and read with the generic NTuple writer and reader, with
no experiment specific I/O code: only the event model dictionary is needed.

The chain is checked by the tests `Sim.pytest.test_basic_sim_job` and
`Ana.pytest.test_basic_ana_job`.

See the [documentation](../../docs/source/HowTos/experiment_example.rst) for a
walk-through of the code and for the description of the steps of a complete
chain (including those not implemented here, like the trigger).
