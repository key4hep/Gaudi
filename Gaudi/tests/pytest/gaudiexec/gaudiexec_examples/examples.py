#####################################################################################
# (c) Copyright 2022-2026 CERN for the benefit of the LHCb and ATLAS collaborations #
#                                                                                   #
# This software is distributed under the terms of the Apache version 2 licence,     #
# copied verbatim in the file "LICENSE".                                            #
#                                                                                   #
# In applying this licence, CERN does not waive the privileges and immunities       #
# granted to it by virtue of its status as an Intergovernmental Organization        #
# or submit itself to any jurisdiction.                                             #
#####################################################################################
import sys
from contextlib import contextmanager
from types import MappingProxyType

from pydantic import model_validator

from Gaudi.Exec import Options


class ExampleOptions(Options):
    evt_max: int
    output_level: int = 3
    message: str = "Hello"


class DerivedOptions(ExampleOptions):
    extra: str = "derived"


class ContextOptions(ExampleOptions):
    from_gaudiexec: bool = False

    @model_validator(mode="before")
    @classmethod
    def check_context(cls, data, info):
        if info.context and info.context.get("gaudiexec"):
            data = {**data, "from_gaudiexec": True}
        return data


def with_context(options: ContextOptions):
    return do_nothing(options)


options_data = {
    "evt_max": 0,
}


def do_nothing(options: ExampleOptions):
    from GaudiConfig2.Configurables import ApplicationMgr, MessageSvc

    return [
        ApplicationMgr(EvtMax=options.evt_max, EvtSel="NONE"),
        MessageSvc(OutputLevel=options.output_level),
    ]


def as_mapping(options: ExampleOptions):
    return {c.name: c for c in do_nothing(options)}


def print_args(options: ExampleOptions, *args):
    print(f"options={options!r}")
    print(f"args={list(args)!r}")
    sys.stdout.flush()
    return do_nothing(options)


def bad_function(options: ExampleOptions):
    raise TypeError("Something is wrong")


def execption_with_chain(options: ExampleOptions):
    try:
        try:
            raise Exception("Exception 1")
        except Exception:
            raise Exception("Exception 2")
    except Exception:
        raise Exception("Exception 3")


def return_none(options: ExampleOptions):
    return None


def do_something_2022(options: ExampleOptions):
    return do_nothing(None)


def do_something_2023(options: ExampleOptions, *args):
    return do_nothing(None)


def do_something_2024(arg1, arg2):
    return do_nothing(None)


def wrong_args():
    return do_nothing(None)


def no_type_hint(options):
    return do_nothing(options)


def bad_type_hint(options: int):
    return do_nothing(options)


def with_breakpoint(options: ExampleOptions):
    breakpoint()
    return do_nothing(options)


def exit_with_code(options: ExampleOptions, code):
    sys.exit(int(code))


def killed_by_signal(options: ExampleOptions):
    import os
    import signal

    os.kill(os.getpid(), signal.SIGKILL)


def report_pid(options: ExampleOptions):
    import os

    print(f"config_pid={os.getpid()}")
    sys.stdout.flush()
    return do_nothing(options)


mapping_data = MappingProxyType({"evt_max": 0, "message": "from a mapping"})

# Count how many times this module is executed
sys.modules.setdefault("_gaudiexec_example_loads", [])
sys.modules["_gaudiexec_example_loads"].append(__name__)


def count_loads(options: ExampleOptions):
    print(f"loads={len(sys.modules['_gaudiexec_example_loads'])}")
    sys.stdout.flush()
    return do_nothing(options)


def register_atexit(options: ExampleOptions, path):
    import atexit
    from pathlib import Path

    atexit.register(Path(path).write_text, "atexit ran")
    return do_nothing(options)


def both_styles(options: ExampleOptions, old_value, new_value):
    """Set MessageSvc.Format with old and new style configurables"""
    from Configurables import MessageSvc as OldMessageSvc
    from GaudiConfig2.Configurables import ApplicationMgr, MessageSvc

    old = OldMessageSvc()
    if old_value != "-":
        old.Format = old_value
    new = MessageSvc(OutputLevel=options.output_level)
    if new_value != "-":
        new.Format = new_value
    return [ApplicationMgr(EvtMax=options.evt_max, EvtSel="NONE"), new]


def c_printf(options: ExampleOptions):
    import ctypes

    ctypes.CDLL(None).printf(b"printed from C\n")
    return do_nothing(options)


class ContextOptions2(ExampleOptions):
    @contextmanager
    def gaudiexec_context(self):
        global _IN_CONTEXT
        _IN_CONTEXT = True
        try:
            yield
        finally:
            _IN_CONTEXT = False


_IN_CONTEXT = False


def with_cu(options: ContextOptions2):
    from Configurables import MessageSvc

    from GaudiKernel.Configurable import ConfigurableUser

    class ExampleCU(ConfigurableUser):
        __slots__ = {"Hook": None}

        def __apply_configuration__(self):
            state = "applied in context" if _IN_CONTEXT else "applied outside"
            MessageSvc().Format = state

    ExampleCU(Hook=print)
    return do_nothing(options)[:1]


def as_generator(options: ExampleOptions):
    yield from do_nothing(options)


def set_app_name(options: ExampleOptions, name, style):
    from GaudiConfig2.Configurables import ApplicationMgr

    if style == "old":
        from Configurables import ApplicationMgr as OldApplicationMgr

        OldApplicationMgr(AppName=name)
        return [MessageSvc_for(options)]
    app = ApplicationMgr(EvtMax=options.evt_max, EvtSel="NONE", AppName=name)
    return [app]


def MessageSvc_for(options):
    from GaudiConfig2.Configurables import MessageSvc

    return MessageSvc(OutputLevel=options.output_level)
