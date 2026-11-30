"""SDK-free checks for the isolated DOS compiler wrapper."""

import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import MagicMock, patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from dos_cc1 import compile_dos, _wsl_launcher as real_wsl_launcher


class DosCompilerTests(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory()
        self.addCleanup(self.temporary.cleanup)
        self.root = Path(self.temporary.name)
        self.compiler = self.root / "compiler.exe"
        self.runtime = self.root / "runtime.exe"
        self.source = self.root / "source.i"
        self.output = self.root / "output.s"
        for path in (self.compiler, self.runtime, self.source):
            path.write_bytes(b"fixture")

    def simulate(self, marker="OK", assembly=b"unaltered assembly\r\n", returncode=0):
        def run(command, **kwargs):
            work = Path(kwargs["cwd"])
            self.assertEqual(work.parent, self.root)
            self.assertNotEqual(work, self.root)
            self.assertIn("-silent", command)
            self.assertEqual((work / "INPUT.I").read_bytes(), b"fixture")
            if marker is not None:
                (work / "STATUS.TXT").write_text(marker)
            if assembly is not None:
                (work / "OUTPUT.S").write_bytes(assembly)
            return subprocess.CompletedProcess(command, returncode, "", "")
        return run

    def compile(self):
        compile_dos(self.compiler, self.runtime, self.source, self.output, ["-quiet", "-O2", "-G0"])

    def test_success_copies_verbatim_and_cleans_private_directory(self):
        with patch("dos_cc1.subprocess.run", side_effect=self.simulate()):
            self.compile()
        self.assertEqual(self.output.read_bytes(), b"unaltered assembly\r\n")
        self.assertFalse(list(self.root.glob("doscc1-*")))

    def test_failures_do_not_publish_partial_output(self):
        for marker, assembly, code in (("FAILED", b"partial", 0), (None, b"partial", 0),
                                       ("OK", b"", 0), ("OK", None, 0), ("OK", b"partial", 1)):
            with self.subTest(marker=marker, assembly=assembly, code=code):
                with patch("dos_cc1.subprocess.run", side_effect=self.simulate(marker, assembly, code)):
                    with self.assertRaises(OSError):
                        self.compile()
                self.assertFalse(self.output.exists())

    def test_timeout_fails_closed(self):
        with patch("dos_cc1.subprocess.run", side_effect=subprocess.TimeoutExpired("runtime", 60)):
            with self.assertRaisesRegex(OSError, "timed out"):
                self.compile()
        self.assertFalse(self.output.exists())
        self.assertFalse(list(self.root.glob("doscc1-*")))

    def test_shell_metacharacters_are_rejected(self):
        for flag in ("-O2&exit", "-O2 >file", "-O2\nexit", '"-O2"'):
            with self.subTest(flag=flag), self.assertRaises(ValueError):
                compile_dos(self.compiler, self.runtime, self.source, self.output, [flag])


class WslCompilerTests(DosCompilerTests):
    def setUp(self):
        super().setUp()
        self.runtime = self.root / "runtime.json"
        self.descriptor = dict(backend="wsl", distribution="WE3-Ubuntu-24.04",
                               user="we3build", executable="/usr/bin/dosbox-x")
        self.runtime.write_text(json.dumps(self.descriptor))
        self.launcher = self.root / "trusted-wsl.exe"
        self.launcher.write_bytes(b"fixture")
        launcher_patch = patch("dos_cc1._wsl_launcher", return_value=self.launcher)
        launcher_patch.start()
        self.addCleanup(launcher_patch.stop)

    def private_work(self, kwargs):
        self.assertEqual(Path(kwargs["cwd"]), self.output.parent.resolve())
        directories = list(self.output.parent.glob("doscc1-*"))
        self.assertEqual(len(directories), 1)
        self.assertNotEqual(directories[0], Path(kwargs["cwd"]))
        return directories[0]

    def simulate(self, marker="OK", assembly=b"unaltered assembly\r\n", returncode=0):
        native = super().simulate(marker, assembly, returncode)
        def run(command, **kwargs):
            self.assertEqual(command[:6], [str(self.launcher), "--distribution", "WE3-Ubuntu-24.04",
                                           "--user", "we3build", "--exec"])
            self.assertNotIn("shell", kwargs)
            self.assertEqual(kwargs["env"]["WSL_UTF8"], "1")
            if command[6] == "/usr/bin/id":
                self.assertEqual(command[7:], ["-u"])
                return subprocess.CompletedProcess(command, 0, "1000\n", "")
            if command[6] == "/usr/bin/head":
                self.assertEqual(command[7:], ["-c", "4", "--", "/usr/bin/dosbox-x"])
                return subprocess.CompletedProcess(command, 0, "\x7fELF", "")
            if command[6] == "/usr/bin/wslpath":
                self.assertEqual(command[7:9], ["-a", "-u"])
                return subprocess.CompletedProcess(command, 0, "/mnt/c/private root/" + Path(command[-1]).name + "\n", "")
            self.assertEqual(command[6:13], ["/usr/bin/env", "SDL_VIDEODRIVER=dummy",
                             "SDL_AUDIODRIVER=dummy", "/usr/bin/timeout", "--kill-after=5s", "60s", "/usr/bin/dosbox-x"])
            work = self.private_work(kwargs)
            self.assertIn('mount c "/mnt/c/private root/' + work.name + '"', (work / "RUN.CONF").read_text())
            self.assertEqual(command[-1], "/mnt/c/private root/" + work.name + "/RUN.CONF")
            self.assertEqual(kwargs["timeout"], 75)
            return native(command, **dict(kwargs, cwd=work))
        return run

    def test_timeout_fails_closed(self):
        with patch("dos_cc1.subprocess.run", side_effect=subprocess.TimeoutExpired("wsl", 15)):
            with self.assertRaisesRegex(OSError, "timed out"):
                self.compile()
        self.assertFalse(self.output.exists())
        self.assertFalse(list(self.root.glob("doscc1-*")))

    def test_bad_descriptors_never_launch(self):
        invalid = [None, [], {}, dict(self.descriptor, backend="native"),
                   dict(self.descriptor, extra="ignored"), dict(self.descriptor, user="root"),
                   dict(self.descriptor, user="a;id"), dict(self.descriptor, distribution="docker-desktop"),
                   dict(self.descriptor, distribution="Ubuntu;id"), dict(self.descriptor, distribution="--exec"),
                   dict(self.descriptor, executable="/mnt/c/dosbox-x.exe"),
                   dict(self.descriptor, executable="/usr/bin/../bin/dosbox-x"),
                   dict(self.descriptor, executable="/usr/bin/dosbox-x;id"),
                   dict(self.descriptor, executable="dosbox-x"), dict(self.descriptor, user=123)]
        for value in invalid:
            with self.subTest(value=value):
                self.runtime.write_text(json.dumps(value))
                with patch("dos_cc1.subprocess.run") as run, self.assertRaises(ValueError):
                    self.compile()
                run.assert_not_called()
        self.runtime.write_text("malformed json")
        with patch("dos_cc1.subprocess.run") as run, self.assertRaises(ValueError):
            self.compile()
        run.assert_not_called()

    def test_non_native_binary_and_conversion_fail_closed(self):
        for stage, stdout, code in (("id", "0\n", 0), ("id", "1000\n", 1),
                                    ("id", "not-a-uid\n", 0), ("head", "MZ\x00\x00", 0), ("head", "", 1),
                                    ("wslpath", "", 1), ("wslpath", "/mnt/c/other\nexit\n", 0),
                                    ("wslpath", '/mnt/c/"\n', 0)):
            with self.subTest(stage=stage, stdout=stdout):
                normal = self.simulate()
                def run(command, **kwargs):
                    if command[6] == "/usr/bin/" + stage:
                        return subprocess.CompletedProcess(command, code, stdout, "preserved diagnostic")
                    return normal(command, **kwargs)
                with patch("dos_cc1.subprocess.run", side_effect=run), self.assertRaises((OSError, ValueError)):
                    self.compile()
                self.assertFalse(self.output.exists())

    def test_windows_and_linux_path_tokens_are_not_shell_commands(self):
        strange = self.root / "spaces ' dollar$ (literal)"
        strange.mkdir()
        self.output = strange / "output.s"
        def run(command, **kwargs):
            if command[6] == "/usr/bin/id":
                return subprocess.CompletedProcess(command, 0, "1000\n", "")
            if command[6] == "/usr/bin/head":
                return subprocess.CompletedProcess(command, 0, "\x7fELF", "")
            if command[6] == "/usr/bin/wslpath":
                self.assertEqual(Path(command[-1]).parent, strange)
                return subprocess.CompletedProcess(command, 0, "/mnt/c/spaces ' dollar$ (literal)/" + Path(command[-1]).name + "\n", "")
            work = self.private_work(kwargs)
            self.assertIn("spaces ' dollar$ (literal)", command[-1])
            self.assertNotIn("shell", kwargs)
            (work / "STATUS.TXT").write_text("OK")
            (work / "OUTPUT.S").write_bytes(b"untouched\r\n")
            return subprocess.CompletedProcess(command, 0, "", "")
        with patch("dos_cc1.subprocess.run", side_effect=run):
            self.compile()
        self.assertEqual(self.output.read_bytes(), b"untouched\r\n")

    def test_runtime_failure_preserves_existing_output_and_reports_diagnostics(self):
        self.output.write_bytes(b"previous output")
        normal = self.simulate(marker="FAILED", assembly=b"partial", returncode=124)
        def run(command, **kwargs):
            result = normal(command, **kwargs)
            if "/usr/bin/timeout" in command:
                (self.private_work(kwargs) / "CC1.LOG").write_text("compiler diagnostic")
            return result
        with patch("dos_cc1.subprocess.run", side_effect=run):
            with self.assertRaisesRegex(OSError, "runtime=124.*compiler diagnostic"):
                self.compile()
        self.assertEqual(self.output.read_bytes(), b"previous output")

    def test_additional_dos_and_shell_metacharacters_are_rejected(self):
        for flag in ("-O2%PATH%", "-O2^exit", "-O2\x00", "-O2;exit", "-O2`exit`", "-O2$(exit)"):
            with self.subTest(flag=flag), self.assertRaises(ValueError):
                compile_dos(self.compiler, self.runtime, self.source, self.output, [flag])

    def test_host_runtime_timeout_and_command_line_limit(self):
        normal = self.simulate()
        def run(command, **kwargs):
            if "/usr/bin/timeout" in command:
                raise subprocess.TimeoutExpired(command, 75)
            return normal(command, **kwargs)
        with patch("dos_cc1.subprocess.run", side_effect=run):
            with self.assertRaisesRegex(OSError, "timed out after 75 seconds"):
                self.compile()
        self.assertFalse(list(self.root.glob("doscc1-*")))
        with patch("dos_cc1.subprocess.run") as run, self.assertRaisesRegex(ValueError, "command-line limit"):
            compile_dos(self.compiler, self.runtime, self.source, self.output, ["-" + "f" * 127])
        run.assert_not_called()

    def test_launcher_and_invalid_encoding_fail_without_native_fallback(self):
        with patch("dos_cc1.os.name", "posix"), self.assertRaisesRegex(ValueError, "Windows host"):
            real_wsl_launcher()
        missing = MagicMock()
        missing.__truediv__.return_value = missing
        missing.is_file.return_value = False
        with patch("dos_cc1.os.name", "nt"), patch("dos_cc1.Path", return_value=missing):
            with self.assertRaisesRegex(OSError, "missing WSL launcher"):
                real_wsl_launcher()
        self.runtime.write_bytes(b"\xff\xfeinvalid")
        with patch("dos_cc1.subprocess.run") as run, self.assertRaisesRegex(ValueError, "invalid WSL runtime descriptor"):
            self.compile()
        run.assert_not_called()


if __name__ == "__main__":
    unittest.main()
