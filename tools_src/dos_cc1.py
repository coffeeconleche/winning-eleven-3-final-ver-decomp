#!/usr/bin/env python3
"""Run local DOS CC1PSX via a native runtime or explicit WSL JSON descriptor."""

from __future__ import annotations

import argparse
import json
import os
import re
import shutil
import subprocess
import tempfile
from pathlib import Path, PurePosixPath


def _wsl_launcher() -> Path:
    if os.name != "nt":
        raise ValueError("WSL runtime descriptors require a Windows host")
    launcher = Path(os.environ.get("SystemRoot", "C:/Windows")) / "System32" / "wsl.exe"
    if not launcher.is_file():
        raise OSError(f"missing WSL launcher: {launcher}")
    return launcher


def _wsl_descriptor(path: Path) -> dict[str, str]:
    """A JSON file is an explicit runtime choice; never fall back on errors."""
    try:
        descriptor = json.loads(path.read_text(encoding="utf-8"))
    except (UnicodeError, json.JSONDecodeError) as error:
        raise ValueError(f"invalid WSL runtime descriptor: {error}") from error
    if (not isinstance(descriptor, dict)
            or set(descriptor) != {"backend", "distribution", "user", "executable"}
            or not all(isinstance(value, str) for value in descriptor.values())
            or descriptor["backend"] != "wsl"):
        raise ValueError("WSL descriptor requires backend, distribution, user and executable strings")
    distro, user, executable = (descriptor[key] for key in ("distribution", "user", "executable"))
    if (not re.fullmatch(r"[A-Za-z0-9][A-Za-z0-9_.-]{0,63}", distro)
            or distro.lower().startswith("docker-desktop")):
        raise ValueError("WSL distribution must explicitly name a separate Linux distribution")
    if not re.fullmatch(r"[a-z_][a-z0-9_-]{0,31}", user) or user == "root":
        raise ValueError("WSL user must explicitly name an unprivileged Linux account")
    if (not re.fullmatch(r"/[A-Za-z0-9_./-]+", executable)
            or ".." in PurePosixPath(executable).parts
            or str(PurePosixPath(executable)) != executable
            or PurePosixPath(executable).name != "dosbox-x"
            or not executable.startswith(("/usr/bin/", "/usr/local/bin/"))):
        raise ValueError("WSL executable must be an absolute native Linux dosbox-x path under /usr")
    return descriptor


def _wsl_prepare(descriptor: dict[str, str], work: Path, options: dict) -> tuple[list[str], str]:
    prefix = [str(_wsl_launcher()), "--distribution", descriptor["distribution"],
              "--user", descriptor["user"], "--exec"]
    def check(arguments: list[str], purpose: str) -> str:
        try:
            result = subprocess.run(prefix + arguments, capture_output=True, text=True,
                                    errors="replace", timeout=15, **options)
        except subprocess.TimeoutExpired as error:
            raise OSError(f"WSL {purpose} timed out after 15 seconds") from error
        if result.returncode:
            raise OSError(f"WSL {purpose} failed (runtime={result.returncode}): "
                          + (result.stderr or result.stdout)[-2000:])
        return result.stdout
    uid = check(["/usr/bin/id", "-u"], "user identity check").strip()
    if not re.fullmatch(r"[1-9][0-9]*", uid):
        raise OSError("WSL compiler account must have a nonzero numeric UID")
    # Reject Windows executables, including ones renamed or reached by symlinks.
    magic = check(["/usr/bin/head", "-c", "4", "--", descriptor["executable"]], "native runtime check")
    if magic != "\x7fELF":
        raise OSError("WSL DOSBox-X must be a native Linux ELF executable")
    linux_work = check(["/usr/bin/wslpath", "-a", "-u", str(work)], "path conversion").rstrip("\n")
    if (not linux_work.startswith("/") or any(c in linux_work for c in '\x00\r\n"%')
            or ".." in PurePosixPath(linux_work).parts
            or PurePosixPath(linux_work).name != work.name):
        raise ValueError("WSL path conversion returned an unsafe private workspace path")
    return prefix, linux_work


def compile_dos(
    compiler: Path, dosbox: Path, source: Path, output: Path, flags: list[str]
) -> None:
    """Use a private short-name workspace and require the compiler's success marker."""
    for path in (compiler, dosbox, source):
        if not path.is_file():
            raise OSError(f"missing DOS compilation input/tool: {path}")
    if any(not re.fullmatch(r"-[A-Za-z0-9_=+.,/-]+", flag) for flag in flags):
        raise ValueError("DOS compiler flags must be single, shell-safe option tokens")
    command = "CC1PSX.EXE " + " ".join(flags) + " INPUT.I -o OUTPUT.S >CC1.LOG"
    if len(command) > 126:
        raise ValueError("DOS compiler command exceeds the DOS command-line limit")
    descriptor = _wsl_descriptor(dosbox) if dosbox.suffix.lower() == ".json" else None
    output.parent.mkdir(parents=True, exist_ok=True)
    # Mount only this disposable directory, not the repository or the SDK.
    with tempfile.TemporaryDirectory(prefix="doscc1-", dir=output.parent) as temporary:
        work = Path(temporary).resolve()
        if any(c in str(work) for c in '\x00"\n\r%'):
            raise ValueError("unsupported quote/newline in DOS mount path")
        shutil.copyfile(compiler, work / "CC1PSX.EXE")
        shutil.copyfile(source, work / "INPUT.I")
        (work / "RUN.BAT").write_text(
            "@echo off\n" + command + "\n"
            "if errorlevel 1 goto failed\n"
            "echo OK>STATUS.TXT\n"
            "goto done\n:failed\necho FAILED>STATUS.TXT\n:done\n",
            encoding="ascii", newline="\r\n",
        )
        options: dict = {}
        if os.name == "nt":
            startup = subprocess.STARTUPINFO()
            startup.dwFlags |= subprocess.STARTF_USESHOWWINDOW
            startup.wShowWindow = 0
            options.update(startupinfo=startup, creationflags=subprocess.CREATE_NO_WINDOW)
        if descriptor:
            options["env"] = dict(os.environ, WSL_UTF8="1")
        prefix, mount = _wsl_prepare(descriptor, work, options) if descriptor else ([], str(work))
        config = work / "RUN.CONF"
        config.write_text(
            "[sdl]\noutput=surface\nautolock=false\nshowmenu=false\nwaitonerror=false\n"
            "[dosbox]\nmemsize=64\n[cpu]\ncore=normal\ncycles=max\n"
            "[mixer]\nnosound=true\n[joystick]\njoysticktype=none\n"
            "[midi]\nmpu401=none\nmididevice=none\n[autoexec]\n"
            f'mount c "{mount}"\nc:\nRUN.BAT\nexit\n',
            encoding="utf-8",
        )
        argv = [str(dosbox.resolve()), "-silent", "-noconsole", "-conf", str(config)]
        if descriptor:
            # GNU timeout owns the runtime process group, so host timeouts cannot
            # leave an indefinitely running Linux compiler behind.
            argv = prefix + ["/usr/bin/env", "SDL_VIDEODRIVER=dummy", "SDL_AUDIODRIVER=dummy",
                             "/usr/bin/timeout", "--kill-after=5s", "60s", descriptor["executable"],
                             "-silent", "-noconsole", "-conf", mount + "/RUN.CONF"]
        try:
            result = subprocess.run(
                # WSL interop can retain the Windows current-directory handle
                # briefly after exit. Do not pin the directory we must remove;
                # DOS still mounts only the private directory from RUN.CONF.
                argv, cwd=output.parent.resolve() if descriptor else work,
                capture_output=True, text=True, errors="replace",
                timeout=75 if descriptor else 60, **options,
            )
        except subprocess.TimeoutExpired as error:
            raise OSError(f"DOS compiler timed out after {75 if descriptor else 60} seconds") from error
        status = work / "STATUS.TXT"
        assembly = work / "OUTPUT.S"
        log = work / "CC1.LOG"
        diagnostics = log.read_text(encoding="ascii", errors="replace") if log.is_file() else ""
        if (result.returncode or not status.is_file() or status.read_text().strip() != "OK"
                or not assembly.is_file() or not assembly.stat().st_size):
            marker = status.read_text().strip() if status.is_file() else "missing"
            raise OSError(f"DOS compiler failed (runtime={result.returncode}, marker={marker!r}, "
                          f"assembly={assembly.is_file()}): "
                          + (diagnostics or result.stderr or result.stdout)[-2000:])
        # Copy the compiler's output verbatim. No instruction rewriting or patching.
        shutil.copyfile(assembly, output)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", required=True, type=Path)
    parser.add_argument("--dosbox", required=True, type=Path,
                        help="native DOSBox-X executable or explicit WSL .json runtime descriptor")
    parser.add_argument("--input", required=True, type=Path)
    parser.add_argument("--output", required=True, type=Path)
    parser.add_argument("flags", nargs=argparse.REMAINDER)
    args = parser.parse_args()
    flags = args.flags[1:] if args.flags[:1] == ["--"] else args.flags
    try:
        compile_dos(args.compiler, args.dosbox, args.input, args.output, flags)
    except (OSError, ValueError) as error:
        parser.exit(1, f"dos cc1: {error}\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
