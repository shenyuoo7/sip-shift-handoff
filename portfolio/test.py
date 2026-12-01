"""Compile the normalized handover journal reader and replay two shifts."""
from pathlib import Path
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent

with tempfile.TemporaryDirectory() as directory:
    tool = Path(directory) / "handover"
    journal = Path(directory) / "shift.tsv"
    subprocess.run(["g++", "-std=c++17", "-Wall", "-Wextra", "-Werror",
                    str(HERE / "handover.cpp"), "-o", str(tool)], check=True)
    def run():
        return subprocess.run([tool, journal], text=True, capture_output=True)
    journal.write_text(
        "a\ttransfer_started\tsip:102@example.invalid\n"
        "b\tmissed\tsip:103@example.invalid\n"
        "c\ttransfer_started\tsip:104@example.invalid\n"
        "a\ttransfer_connected\tsip:102@example.invalid\n"
        "d\ttransfer_started\tsip:105@example.invalid\n"
        "d\ttransfer_failed\tsip:105@example.invalid\n"
        "c\ttransfer_started\tsip:104@example.invalid\n", encoding="ascii")
    first = run()
    assert first.returncode == 0, first.stderr
    assert first.stdout == (
        "handover_id\tstatus\tpeer\n"
        "b\tcallback_required\tsip:103@example.invalid\n"
        "c\ttransfer_pending\tsip:104@example.invalid\n"
        "d\tcallback_required\tsip:105@example.invalid\n")
    # A later shift marks this caller handled and launches a fresh process.
    with journal.open("a", encoding="ascii") as log:
        log.write("b\tcallback_connected\tsip:103@example.invalid\n")
    assert "b\t" not in run().stdout
    with journal.open("a", encoding="ascii") as log:
        log.write("c\ttransfer_connected\tsip:104@example.invalid\n"
                  "c\ttransfer_failed\tsip:104@example.invalid\n")
    assert run().returncode == 2
    journal.write_text("x\ttransfer_started\tsip:102@example.invalid\n"
                       "x\ttransfer_connected\tsip:103@example.invalid\n", encoding="ascii")
    assert run().returncode == 2
    journal.write_text("x\ttransfer_started\tsip:102@example.invalid", encoding="ascii")
    assert run().returncode == 2
print("PASS: missed call, success/failure, redelivery, restart and malformed journal")
