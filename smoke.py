"""Render one frame per edit, plus the wave/title transition and final fade."""
from pathlib import Path
import subprocess
import tempfile

from render import EXE, FRAMES, FPS, ROOT


def main():
    edits = [float(s.split()[0]) for s in
             (ROOT / "data/cuts.dat").read_text().splitlines() if s.strip()]
    if len(edits) != 119 or sorted(edits) != edits:
        raise ValueError("Unexpected edit list")
    samples = [(a + b) / 2 for a, b in zip(edits, edits[1:] + [FRAMES / FPS])]
    samples.extend([3.13, 3.5, 3.83, 5.35, (FRAMES - 0.5) / FPS])
    samples.sort()
    if not EXE.is_file():
        raise SystemExit("Run build.bat first")
    with tempfile.NamedTemporaryFile(
        mode="w", dir=EXE.parent, encoding="ascii", delete=False
    ) as f:
        for t in samples:
            f.write(f"{t:.7f} 0\n")
    path = Path(f.name)
    try:
        with subprocess.Popen(
            [str(EXE), "384", "1", str(path.relative_to(ROOT))],
            cwd=ROOT, stdout=subprocess.PIPE,
        ) as proc:
            frame_size = 384 * 216 * 4
            for t in samples:
                frame = proc.stdout.read(frame_size)
                if len(frame) != frame_size:
                    raise RuntimeError(f"Missing pixels at {t:.3f}s")
                if 0.5 < t < 237 and max(frame[2::4]) - min(frame[2::4]) < 8:
                    proc.kill()
                    raise RuntimeError(f"Check low contrast at {t:.3f}s")
            if proc.stdout.read(1) or proc.wait() != 0:
                raise RuntimeError("Unexpected output or renderer exit")
    finally:
        path.unlink(missing_ok=True)
    print(f"Passed {len(samples)} frames across {len(edits)} edits")


if __name__ == "__main__":
    main()
