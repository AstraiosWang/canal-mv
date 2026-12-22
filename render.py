"""Render a frame range directly from the Canal XX scene sources."""
import argparse
import math
from pathlib import Path
import subprocess
import tempfile

import imageio_ffmpeg

ROOT = Path(__file__).resolve().parent
EXE = ROOT / "build" / "score.exe"
FPS = 60
FRAMES = 14345


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--audio", type=Path, help="optional full-length local recording")
    parser.add_argument("--start", type=float, default=0, help="start time in seconds")
    parser.add_argument("--duration", type=float, help="seconds to render, default to the end")
    parser.add_argument("--width", type=int, default=1920, help="16:9 output, multiple of 32")
    parser.add_argument("--scale", type=float, default=2.0, help="spatial supersampling factor")
    parser.add_argument("--out", type=Path, default=ROOT / "output" / "Canal_XX.mp4")
    args = parser.parse_args()
    if not EXE.is_file():
        parser.error("Run build.bat first")
    if args.width % 32 or not 320 <= args.width <= 3840 or not 1 <= args.scale <= 2:
        parser.error("Use a width in 320..3840 divisible by 32 and a scale in 1..2")
    if not 0 <= args.start < FRAMES / FPS:
        parser.error("Invalid start time")
    first = round(args.start * FPS)
    last = FRAMES
    if args.duration is not None:
        if not math.isfinite(args.duration) or args.duration <= 0:
            parser.error("Duration must be positive")
        last = min(last, first + round(args.duration * FPS))
    if last <= first:
        parser.error("Empty frame range")
    if args.audio and not args.audio.is_file():
        parser.error("Audio file not found")
    dest = args.out.resolve()
    if dest.suffix.lower() != ".mp4" or dest.exists():
        parser.error("Choose a new .mp4 output path")
    for name in ("score.txt", "cuts.dat", "amps.bin", "notes.dat", "strings.dat"):
        if not (ROOT / "data" / name).is_file():
            parser.error(f"Missing data/{name}")
    dest.parent.mkdir(parents=True, exist_ok=True)
    width = args.width
    count = last - first
    ff = imageio_ffmpeg.get_ffmpeg_exe()
    with tempfile.TemporaryDirectory(dir=dest.parent) as folder:
        work = Path(folder)
        target = work / "film.mp4"
        # Use an ASCII relative path for std::ifstream on Windows.
        with tempfile.NamedTemporaryFile(
            dir=EXE.parent, mode="w", encoding="ascii", delete=False
        ) as cue:
            cue.write(f"{first / FPS:.9f} {last / FPS:.9f}\n")
        times = Path(cue.name)
        command = [str(EXE), str(width), str(args.scale), str(times.relative_to(ROOT))]
        encode = [
            ff, "-hide_banner", "-loglevel", "error", "-f", "rawvideo",
            "-pix_fmt", "rgba", "-s", f"{width}x{width * 9 // 16}",
            "-framerate", str(FPS), "-i", "pipe:0",
        ]
        if args.audio:
            encode += ["-ss", str(first / FPS), "-i", str(args.audio.resolve()),
                       "-map", "1:a:0", "-c:a", "aac", "-b:a", "320k",
                       "-af", "apad", "-ar", "48000"]
        encode += [
            "-map", "0:v:0", "-t", str(count / FPS),
            "-vf", "scale=out_color_matrix=bt709:out_range=tv,format=yuv420p",
            "-colorspace", "bt709", "-color_primaries", "bt709", "-color_trc", "bt709",
            "-c:v", "libx264", "-crf", "15", "-preset", "veryfast", "-threads", "8",
            "-g", "120", "-map_metadata", "-1", "-movflags", "+faststart", str(target),
        ]
        try:
            with subprocess.Popen(command, cwd=ROOT, stdout=subprocess.PIPE) as gpu:
                try:
                    with subprocess.Popen(encode, stdin=gpu.stdout) as encoder:
                        gpu.stdout.close()
                        if encoder.wait():
                            raise RuntimeError("FFmpeg failed")
                    if gpu.wait():
                        raise RuntimeError(f"Renderer exited with code {gpu.returncode}")
                finally:
                    if gpu.poll() is None:
                        gpu.kill()
        finally:
            times.unlink(missing_ok=True)
        target.rename(dest)
    print(f"{dest}  ({count} frames at {FPS} fps)")


if __name__ == "__main__":
    main()
