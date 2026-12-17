#!/usr/bin/env python3
"""Back up both Corne halves, then flash and verify both.

Needs no input once started: the keyboard being flashed cannot type while it is
in its bootloader, so the script only waits for each half to appear.
"""

import datetime
import hashlib
import pathlib
import re
import shutil
import subprocess
import sys
import time

# Flash IDs from the board notes.
HALVES = {"0xE66550A1475F4323": "left", "0xE66550A147898D23": "right"}
BACKUPS = pathlib.Path(__file__).resolve().parent.parent / "backups"
TIMEOUT = 300
# The host resets a new bootloader device while attaching its mass storage
# drive, which aborts a transfer already in progress.
SETTLE = 5
ATTEMPTS = 3

ENTER = (
    "hold NAV + SYM. On the TYPE/GAME firmware also hold J, check for SYSTEM, "
    "then tap B. On the older firmware press the bottom outer-left key instead"
)


def picotool(*args):
    return subprocess.run(["picotool", *args], capture_output=True, text=True)


def checked(log, *args):
    """Run a verifying picotool command until its verification passes.

    Saving only reads flash and loading rewrites the same image, so both are
    safe to repeat.
    """
    for _ in range(ATTEMPTS):
        result = picotool(*args)
        output = (result.stdout + result.stderr).replace("\r", "\n")
        with log.open("a") as file:
            file.write(output)
        if not result.returncode and re.search(r"^\s*OK\s*$", output, re.M):
            return
        time.sleep(SETTLE)
    sys.exit(f"picotool {args[0]} failed {ATTEMPTS} times; see {log}")


def bootloader_ids():
    result = picotool("info", "-a")
    if result.returncode:
        return []
    return re.findall(r"flash id:\s*(0x[0-9A-Fa-f]+)", result.stdout)


def wait_for(present):
    """Wait until a half is, or is no longer, in its bootloader."""
    deadline = time.monotonic() + TIMEOUT
    while time.monotonic() < deadline:
        ids = bootloader_ids()
        if bool(ids) == present:
            return ids
        time.sleep(1)
    state = "enter" if present else "leave"
    sys.exit(f"Timed out waiting for a half to {state} the bootloader.")


def next_step(backed_up, flashed):
    for name in HALVES.values():
        if name not in backed_up:
            side = name
            break
    else:
        side = next(name for name in HALVES.values() if name not in flashed)
    return (
        f"\nNext, the {side} half: unplug the computer's USB cable, plug it into "
        f"the {side} half (leave the halves linked), then {ENTER}."
    )


def main():
    if len(sys.argv) != 2:
        sys.exit("usage: flash.py IMAGE.uf2")
    source = pathlib.Path(sys.argv[1])

    stamp = datetime.datetime.now().strftime("%Y-%m-%d-%H%M%S")
    snapshot = BACKUPS / stamp
    snapshot.mkdir()
    # Flash a copy, so a rebuild during the run cannot change the image.
    image = pathlib.Path(shutil.copy(source, snapshot))
    digest = hashlib.sha256(image.read_bytes()).hexdigest()
    print(f"Image {source.name}\nSHA-256 {digest}\nSnapshot {snapshot}")

    backed_up, flashed = set(), set()
    print(next_step(backed_up, flashed), flush=True)
    while len(flashed) < len(HALVES):
        ids = wait_for(True)
        if len(ids) != 1 or ids[0] not in HALVES:
            sys.exit(f"Expected one Corne half in the bootloader, found {ids}.")
        side = HALVES[ids[0]]
        time.sleep(SETTLE)

        if side not in backed_up:
            print(f"Backing up the {side} half...", flush=True)
            dump = snapshot / f"{side}-before.uf2"
            checked(snapshot / f"{side}-save.log", "save", "-a", "-v", str(dump))
            with (snapshot / "SHA256SUMS").open("a") as sums:
                sums.write(f"{hashlib.sha256(dump.read_bytes()).hexdigest()}  {dump.name}\n")
            backed_up.add(side)

        # Neither half is overwritten until both have a verified backup.
        if len(backed_up) == len(HALVES) and side not in flashed:
            print(f"Flashing the {side} half...", flush=True)
            checked(snapshot / f"{side}-load.log", "load", "-v", str(image))
            flashed.add(side)

        if picotool("reboot").returncode:
            sys.exit(f"Could not reboot the {side} half.")
        wait_for(False)
        if len(flashed) < len(HALVES):
            print(next_step(backed_up, flashed), flush=True)

    print(
        "\nBoth halves flashed and verified. Reconnect USB to the left half and "
        "check typing and the changed bindings."
    )


if __name__ == "__main__":
    main()
