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
from contextlib import contextmanager

from pydantic import BaseModel, ConfigDict

__all__ = ("Options",)


class Options(BaseModel):
    """Base class for the options object passed to ``gaudiexec`` functions.

    Applications subclass this to declare the options they accept. The class
    used for a given job is taken from the type hint of the first argument of
    the function being run::

        from Gaudi.Exec import Options

        class MyOptions(Options):
            evt_max: int = -1

        def my_job(options: MyOptions):
            ...

    Unknown keys are rejected and the resulting object is immutable.
    """

    model_config = ConfigDict(frozen=True, extra="forbid")

    @contextmanager
    def gaudiexec_context(self):
        """Context entered around the call to the user function.

        Subclasses can override this to set up application specific state
        that depends on the options, for example default values that are
        bound globally for the duration of the configuration.
        """
        yield
