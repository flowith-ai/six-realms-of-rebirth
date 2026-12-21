# Six Realms of Rebirth

[Chinese edition of this guide](README.zh-CN.md) · [English film](https://github.com/flowith-ai/six-realms-of-rebirth/releases/download/v1.0.0/six-realms-en.mp4) · [Chinese film](https://github.com/flowith-ai/six-realms-of-rebirth/releases/download/v1.0.0/six-realms-zh.mp4)

![The six worlds fold into one wheel](docs/assets/cycle.jpg)

**60 seconds · 1,800 frames · one continuous camera · 2048 × 858**

The petals of a bronze wheel open in the arms of the Lord of Death. The camera pauses above Mount Meru, dives beside the falls and races through six realms. As the world recedes, the whole journey fits inside the wheel.

| Heaven | Asuras | Humans |
| --- | --- | --- |
| ![A monastery above the falls](docs/assets/meru.jpg) | ![Rahu reaching for the sun](docs/assets/rahu.jpg) | ![Lanterns in the rain](docs/assets/city.jpg) |

## Make a dedication

**[Make this film on Flowith](https://flowith.io/community/six-realms-of-rebirth?utm_source=github&utm_medium=readme&utm_campaign=six_realms)**

Write six short inscriptions for someone you love. Use a seventh line for a dedication. With no custom text the exporter delivers the original streaming edition in the selected language. Each edition keeps the moving camera, the wheel marked **flowith.io** and the original Seed Audio 1.5 score.

[Open the release page](https://flowith-ai.github.io/six-realms-of-rebirth/) · [See the seven cues](STYLE.md)

Flowith brings the agent, model selection, project files and compute together on a canvas. A creator can start with a dedication and a language, then open the canvas for finer control. The template reuses the finished 3D flight and mixed soundtrack. Only the inscriptions need new work. Check the quoted cost on the paid plan before starting a run.

## Run the film kit

Use Python 3.9+, FFmpeg with libx264, ffprobe and a font that covers your script. For Chinese on Linux, install fonts-noto-cjk or pass a font with `--font`.

```sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip install -r requirements.txt
python render.py --out original
python render.py --lines examples/prayer.en.txt --lang en --out dedication
python render.py --lines examples/vows.csv --lang zh --out chinese
```

Each export writes a film, a contact sheet, timed subtitles and a JSON cue sheet to a fresh folder. [See all formats and commands](PROJECT.md). The included editions are compressed for distribution. The [full bitrate release](https://github.com/flowith-ai/six-realms-of-rebirth/releases/tag/v1.0.0) preserves the original English and Chinese masters, including their original wheel inscriptions.

## How the shot works

- [Camera](camera/path.h) · a closed trajectory, the [waterfall dive](camera/descent.h) and a [per-frame track](camera/camera.csv). The last row samples the start of the next loop.
- [Scene and renderer](engine/README.md) · the native Objective-C++ and Metal implementation, including Rahu, the temple, the wheel, lighting, reflection and water. The original 3D production requires separately prepared models and texture arrays. They are excluded from this distribution.
- [Typography](kit/lettering.py) · a portable compositor for personalizing the seven title windows on a scored edition of the same shot.
- [Reusable skill](skills/six-realms-of-rebirth/SKILL.md) · the workflow for making a new edition from a dedication, plain text, CSV or JSON.

Run the input tests with `python3 -B -m unittest discover -s tests`. To inspect the camera on its own, build `camera/track.cpp` with a C++17 compiler.

## Rights

The [MIT license](LICENSE) covers original software. Media, music and incorporated artwork have separate terms. Please keep the [credits, source links and adaptation notices](CREDITS.md) with the work.
