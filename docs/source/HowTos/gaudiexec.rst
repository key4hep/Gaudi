Running applications with ``gaudiexec``
=======================================

``gaudiexec`` runs a Gaudi application whose configuration is produced by a
Python function. The function receives a validated, immutable *options* object
built from YAML/JSON files or Python data, and returns the configurables of
the job::

    gaudiexec my_package.my_module:my_job options.yaml

The command line and the options handling are described precisely in
:doc:`../gaudiexec_spec`. This page shows how to use it.

Writing a job
-------------

Declare the options your job accepts by subclassing
``Gaudi.Exec.Options`` (a `pydantic <https://docs.pydantic.dev/>`_ model) and
use it as the type hint of the first argument of the function:

.. code-block:: python

    # my_job.py
    from GaudiConfig2.Configurables import ApplicationMgr, MessageSvc

    from Gaudi.Exec import Options


    class MyOptions(Options):
        evt_max: int = -1
        output_level: int = 3


    def my_job(options: MyOptions, *args):
        return [
            ApplicationMgr(EvtMax=options.evt_max, EvtSel="NONE"),
            MessageSvc(OutputLevel=options.output_level),
        ]

.. code-block:: yaml

    # options.yaml
    evt_max: 10

.. code-block:: console

    $ gaudiexec my_job.py:my_job options.yaml

The function can return a mapping (for example ``{name: configurable}``) or
any iterable of configurables. Old style configurables that have been
instantiated are included automatically, so ``ConfigurableUser`` based
configuration keeps working.

Unknown keys in the options are rejected, with a suggestion if the key looks
like a typo of a known option.

Options from Python
-------------------

Instead of a file, the options can be a mapping defined in Python, with the
same content as the YAML file above:

.. code-block:: python

    # my_job.py (continued)
    default_options = {"evt_max": 10}

    # my_package/options.py
    defaults = {"evt_max": 100, "output_level": 2}

The mapping is given as ``module:name``, or as ``:name`` for a variable in the
same module as the function. It is validated against the options class of the
function (``MyOptions``) exactly as the content of a file would be:

.. code-block:: console

    $ gaudiexec my_job.py:my_job :default_options   # default_options in my_job.py
    $ gaudiexec my_job.py:my_job my_package.options:defaults

Only one source can be given. To combine options from several places, merge
them into a single file before running the job.

Passing arguments to the function
---------------------------------

Everything after the options is passed to the function as strings, without
being interpreted by ``gaudiexec``:

.. code-block:: console

    $ gaudiexec my_job.py:my_job options.yaml --mode fast -v

calls ``my_job(options, "--mode", "fast", "-v")``. Options of ``gaudiexec``
itself must therefore be given *before* the function (a ``--`` before the
function is also accepted):

.. code-block:: console

    $ gaudiexec --dry-run --export job.opts my_job.py:my_job options.yaml

As the arguments are passed unchanged, the function can parse them with
``argparse``:

.. code-block:: python

    import argparse


    def my_job(options: MyOptions, *args):
        parser = argparse.ArgumentParser(prog="my_job")
        parser.add_argument("--mode", choices=["fast", "full"], default="full")
        parser.add_argument("-v", "--verbose", action="store_true")
        job_args = parser.parse_args(args)
        ...

``my_job.py:my_job options.yaml --help`` then prints the help of the
function, and a usage error exits ``gaudiexec`` with status 2 without running
the job. In general, ``gaudiexec`` exits with the status of the application,
or with the status passed to ``sys.exit`` by the function.

Inspecting the configuration
----------------------------

``--dry-run`` generates the configuration without running the application and
``--export FILE`` writes the full set of options (``.opts``, ``.json``,
``.yaml``; ``-`` writes ``.opts`` to stdout). ``--with-defaults`` also
includes properties left at their default values in the export.

An exported ``.json`` or ``.yaml`` file can be run again without regenerating
the configuration (pass ``--app-type`` again if it was used, as it is not part
of the export)::

    python -m Gaudi.Exec.run job.json

Debugging
---------

``pdb`` (for example a ``breakpoint()`` in the function) can be used directly.

``--gdb`` runs the application under ``gdb``. The configuration is generated
first, without the overhead of the debugger, and ``gdb`` is then started for
the application only, in a new Python process. Use ``run`` at the gdb prompt
to start the job; it can be restarted from gdb without regenerating the
configuration.

``--wrap COMMAND`` works in the same way for any other tool, for example::

    gaudiexec --wrap "valgrind --tool=callgrind" my_job.py:my_job options.yaml
    gaudiexec --wrap "env LD_PRELOAD=libtcmalloc.so" my_job.py:my_job options.yaml

Process isolation
-----------------

By default the configuration is generated in a forked process so that the
memory used by the Python configuration is released before the application
starts. This means that the function should not rely on changes to the
process (such as environment variables or the current directory) applying to
the application, should close any files it writes, and should not register
``atexit`` handlers which remove files the application needs, as they run
when the configuration process exits.

Application specific behaviour
------------------------------

Applications built on Gaudi typically provide their own ``Options`` subclass
with the options common to all of their jobs. ``Options.gaudiexec_context()``
can be overridden to set up state for the duration of the call to the
function:

.. code-block:: python

    from contextlib import contextmanager

    from Gaudi.Exec import Options


    class MyAppOptions(Options):
        debug_configuration: bool = False

        @contextmanager
        def gaudiexec_context(self):
            with my_global_defaults(debug=self.debug_configuration):
                yield

The options are validated with the pydantic context ``{"gaudiexec": True}``.
Validators can use it for behaviour which only makes sense when running a
job, and not when the options class is used directly (e.g. in tests). It is
also set for ``--dry-run`` and ``--export``:

.. code-block:: python

    from pydantic import model_validator

    from Gaudi.Exec import Options


    class MyAppOptions(Options):
        input_files: list[str] = []

        @model_validator(mode="before")
        @classmethod
        def read_input_metadata(cls, data, info):
            if info.context and info.context.get("gaudiexec"):
                data = {**read_metadata(data.get("input_files", [])), **data}
            return data

``--app-type`` selects the Gaudi application class to instantiate (default
``Gaudi::Application``) and ``--override-option-class module:Class`` replaces
the options class declared by the function with a subclass of it, for example
one with additional options used in tests.
