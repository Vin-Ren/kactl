import contextlib
import io
import runpy
import shlex
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch


SCRIPT = Path(__file__).resolve().parents[2] / "content/contest/stress.py"
SUM = """import sys
n, *a = map(int, sys.stdin.read().split())
assert len(a) == n
print(sum(a))
"""


class StressScriptTest(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.directory = Path(self.temp.name)

    def run_case(self, solution, reference):
        commands = []
        for name, source in [("solution file.py", solution),
                             ("reference file.py", reference)]:
            path = self.directory / name
            path.write_text(source)
            commands.append(shlex.join([sys.executable, str(path)]))
        result = subprocess.run(
            [sys.executable, str(SCRIPT), *commands],
            cwd=self.directory, capture_output=True, text=True, timeout=15,
        )
        self.assertEqual(result.returncode, 1, result.stderr)
        return result

    def saved(self, name):
        return (self.directory / name).read_bytes()

    def test_matching_outputs_and_whitespace(self):
        # Stop through a deliberate reference exit after 12 successful cases.
        reference = """import sys
from pathlib import Path
p = Path('calls')
count = int(p.read_text()) if p.exists() else 0
p.write_text(str(count + 1))
if count == 12: sys.exit(7)
n, *a = map(int, sys.stdin.read().split())
print('  ', sum(a), '\\n\\n')
"""
        result = self.run_case(SUM, reference)
        self.assertEqual(result.stdout.splitlines()[:13],
                         [str(i) for i in range(13)])
        self.assertIn("FAIL 12 exit 0 7", result.stdout)

    def test_mismatch_saves_input_and_answers(self):
        result = self.run_case("print(-100000)\n", SUM)
        self.assertIn("FAIL 0 exit 0 0", result.stdout)
        n, *a = map(int, self.saved("fail.in").split())
        self.assertEqual(n, len(a))
        self.assertEqual(self.saved("fail.out").split(), [b"-100000"])
        self.assertEqual(self.saved("fail.ans").split(),
                         [str(sum(a)).encode()])

    def test_solution_crash(self):
        result = self.run_case(
            "import sys\nprint('crash', file=sys.stderr)\nsys.exit(3)\n", SUM)
        self.assertIn("FAIL 0 exit 3 0", result.stdout)
        self.assertIn("crash", result.stderr)
        self.assertEqual(self.saved("fail.out"), b"")
        self.assertTrue(self.saved("fail.in"))

    def test_reference_crash(self):
        result = self.run_case(SUM, "import sys\nsys.exit(9)\n")
        self.assertIn("FAIL 0 exit 0 9", result.stdout)
        self.assertEqual(self.saved("fail.ans"), b"")

    def test_seed_replay_and_stderr(self):
        solution = "import sys\nprint('Time: 1 ms', file=sys.stderr)\nprint(-100000)\n"
        self.run_case(solution, SUM)
        first = self.saved("fail.in")
        result = self.run_case(solution, SUM)
        self.assertEqual(first, self.saved("fail.in"))
        self.assertIn("Time: 1 ms", result.stderr)
        self.assertEqual(self.saved("fail.out").split(), [b"-100000"])

    def test_success_message(self):
        output = io.StringIO()
        # Other tests exercise real processes; mock them for the full 10k loop.
        result = subprocess.CompletedProcess([], 0, stdout=b"1\n")
        with patch.object(sys, "argv", [str(SCRIPT), "./sol", "./brute"]), \
             patch("subprocess.run", return_value=result), \
             patch.object(Path, "write_bytes", return_value=0), \
             contextlib.redirect_stdout(output):
            runpy.run_path(str(SCRIPT), run_name="__main__")
        self.assertEqual(output.getvalue().splitlines()[-1], "All tests passed")


if __name__ == "__main__":
    unittest.main()
