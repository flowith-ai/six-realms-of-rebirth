"""Produce an edition of Six Realms of Rebirth and its seven title proofs."""
import argparse
import json
import shutil
import subprocess
import tempfile
from pathlib import Path
from kit import story
from kit.lettering import REALMS, WINDOWS, cartouche

ROOT = Path(__file__).resolve().parent
BASE = ROOT / "editions" / "lotus.mp4"
FILMS = ROOT / "docs" / "films"
FF = ["ffmpeg", "-hide_banner", "-nostdin", "-v", "error", "-xerror", "-n"]


def probe(file):
    cmd = ["ffprobe", "-v", "error", "-show_streams", "-of", "json", str(file)]
    streams = json.loads(subprocess.check_output(cmd))["streams"]
    v, a = ([s for s in streams if s["codec_type"] == k][0] for k in ("video", "audio"))
    info = (v["width"], v["height"], int(v["nb_frames"]), v["avg_frame_rate"], a["codec_name"])
    if info != (2048, 858, 1800, "30/1", "aac") or any(abs(float(t["duration"])-60) > .0334 for t in (v, a)):
        raise ValueError("Check the supplied picture and audio durations.")
    return dict(width=2048, height=858, frames=1800, fps=30, seconds=60, sound=a["codec_name"])


def personalized(lang, verses, font, temp, movie):
    # Both versions share the same engraved aperture and original stereo mix.
    args = [*FF, "-filter_complex_threads", "3", "-i", str(BASE)]
    prior, graphs, offset = "0:v", [], 1
    for i, (line, window) in enumerate(zip(verses, WINDOWS)):
        stamp, (x, y) = cartouche(lang, i, line, font)
        png = temp / f"ink{i}.png"
        stamp.save(png)
        a, b, c, d = window
        args.extend(["-loop", "1", "-framerate", "30", "-t", f"{d-a+.25:.3f}", "-i", str(png)])
        graphs.append(
            f"[{i+offset}:v]format=rgba,fade=in:st=0:d={b-a:.3f}:alpha=1,"
            f"fade=out:st={c-a:.3f}:d={d-c:.3f}:alpha=1,setpts=PTS+{a}/TB[ink{i}]"
        )
        graphs.append(
            f"[{prior}][ink{i}]overlay={x}:{y}:eof_action=pass:repeatlast=0:"
            f"enable='between(t,{a},{d})'[stage{i}]"
        )
        prior = f"stage{i}"
    args.extend(["-filter_complex", ";".join(graphs), "-map", f"[{prior}]", "-map", "0:a:0",
                 "-map_metadata", "0", "-c:a", "copy", "-c:v", "libx264",
                 "-threads", "5", "-crf", "16", "-preset", "fast", "-g", "60", "-pix_fmt", "yuv420p",
                 "-colorspace", "bt709", "-color_primaries", "bt709", "-color_trc", "bt709",
                 "-metadata:s:v:0", "language=" + ("eng" if lang == "en" else "zho"),
                 "-video_track_timescale", "90000", "-movflags", "+faststart", str(movie)])
    subprocess.run(args, check=True)


def export(lang, text, directory, font):
    directory.mkdir(parents=True, exist_ok=True)
    names = ("film.mp4", "realms.jpg", "titles.srt", "timing.json")
    if any((directory / n).exists() for n in names):
        raise FileExistsError("Use a new output directory to keep existing editions intact.")
    verses = story.load(text, lang)
    # Chinese release has a single four-character title at the return.
    if text is None and lang == "zh":
        verses[-1] = ""
    with tempfile.TemporaryDirectory(dir=directory) as scratch:
        temp = Path(scratch)
        movie = temp / names[0]
        if text is None:
            shutil.copyfile(FILMS / f"{lang}.mp4", movie)
        else:
            personalized(lang, verses, font, temp, movie)
        report = probe(movie)
        report.update(language=lang, custom=text is not None, titles=[])
        captions = []
        picks = []
        for i, ((a,b,c,d), line, title) in enumerate(zip(WINDOWS, verses, REALMS[lang]), start=1):
            report["titles"].append(dict(realm=title, verse=line, start=a, end=d))
            picks.append(f"eq(n\\,{round(15*(b+c))})")
            captions.append(f"{i}\n00:00:{a:06.3f} --> 00:00:{d:06.3f}".replace(".", ",") + "\n" + title + ("\n"+line if line else ""))
        (temp / names[2]).write_text("\n\n".join(captions)+"\n", encoding="utf-8")
        (temp / names[3]).write_text(json.dumps(report, ensure_ascii=False, indent=2)+"\n", encoding="utf-8")
        strip = "select="+"+".join(picks)+",scale=768:322,tile=2x4:nb_frames=7:padding=3:color=black"
        subprocess.run([*FF, "-i", str(movie), "-vf", strip, "-frames:v", "1", "-q:v", "2", "-update", "1", str(temp / names[1])], check=True)
        for name in names:
            (temp / name).rename(directory / name)


if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--lang", choices=("zh","en"), default="en")
    cli.add_argument("--lines", type=Path, help="Six verses and an optional dedication in TXT, CSV or JSON")
    cli.add_argument("--font", type=Path, help="Font for custom lettering")
    cli.add_argument("--out", type=Path, default=Path("take"))
    opts = cli.parse_args()
    export(opts.lang, opts.lines, opts.out, opts.font)
