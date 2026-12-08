# (c) Copyright 2026 CERN for the benefit of the LHCb and ATLAS collaborations
#
# This software is distributed under the terms of the Apache version 2 licence,
# copied verbatim in the file "LICENSE".
#
# In applying this licence, CERN does not waive the privileges and immunities
# granted to it by virtue of its status as an Intergovernmental Organization
# or submit itself to any jurisdiction.

"""Check trait diagnostics using the configured compiler and its exact flags."""

import json
import shlex
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory


def main(database, object_file, case, diagnostic):
    # Match the object, not just the source: multi-config generators can emit
    # several commands for the same source, with different compiler flags.
    commands = []
    for entry in json.loads(Path(database).read_text()):
        command = entry.get("arguments") or shlex.split(entry["command"])
        if "-o" in command:
            output = Path(entry["directory"]) / command[command.index("-o") + 1]
            if output.resolve() == Path(object_file).resolve():
                commands.append((entry["directory"], command))
    if len(commands) != 1:
        raise RuntimeError(
            f"Expected one compiler command for {object_file}, got {len(commands)}"
        )
    directory, command = commands[0]
    command[command.index("-DTRAIT_FAILURE=0")] = f"-DTRAIT_FAILURE={case}"
    with TemporaryDirectory(prefix="gaudi-traits-") as temporary:
        # Override object and any enabled dependency destinations. Tests can run
        # in parallel without replacing outputs owned by the build system.
        output = str(Path(temporary) / "traits.o")
        command[command.index("-o") + 1] = output
        for flag, destination in (
            ("-MF", str(Path(temporary) / "traits.d")),
            ("-MT", output),
        ):
            if flag in command:
                command[command.index(flag) + 1] = destination
            elif "-MD" in command or "-MMD" in command:
                # Compilation databases need not enable dependency generation.
                # GCC rejects -MF/-MT on their own, without -MD or -MMD.
                command += [flag, destination]
        result = subprocess.run(
            command,
            cwd=directory,
            text=True,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
        )
    if case == "0":
        if result.returncode:
            raise RuntimeError(f"Positive control failed:\n{result.stdout}")
    elif result.returncode == 0 or diagnostic not in result.stdout:
        raise RuntimeError(
            f"Expected compilation failure containing {diagnostic!r}:\n{result.stdout}"
        )


if __name__ == "__main__":
    main(*sys.argv[1:])
