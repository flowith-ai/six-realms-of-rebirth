# Six Realms of Rebirth · 六道轮回 · 生灭

The composition stays inside this film. Start at the Lord of Death's wheel, dive down the waterfall on Mount Meru, pass Rahu and the fleet, skim the lanterns, plunge into the shoal, cross the hungry ghosts and the chains of hell, then return to the same wheel. One continuous 60-second camera. Keep the original sound and the lettering on the aperture.

## Make an edition

Use Python 3.9 or later with FFmpeg, ffprobe and Pillow. Run from the project root.

```sh
python3 -m pip install -r requirements.txt
python3 render.py --lang zh --out chinese
python3 render.py --lang en --out english
python3 render.py --lang zh --lines examples/prayer.zh.txt --out prayer
python3 render.py --lang en --lines examples/vows.json --out vows
```

An empty brief delivers the original published edition in the chosen language. No new music, footage or rendering is needed. For a custom film, write six verses and optionally one dedication in UTF-8. The wheel remains the final title. Use plain lines, CSV with a zh,en header or JSON arrays as in examples/. Choose a new output directory for each export. For Chinese lettering on Linux install fonts-noto-cjk or supply a font with --font. On macOS the compositor uses Songti SC and Baskerville when present.

## Delivery

- film.mp4 · 2048 × 858, 30 fps, H.264 with the original stereo AAC.
- realms.jpg · seven title moments selected from the exported film.
- titles.srt · a timing reference for the inscriptions already in the image.
- timing.json · frame count, duration, language and the seven caption windows.

The template defaults to English. Both language choices carry the original flowith.io engraving in the opening and closing lotus. Keep the author notices in the MP4 and the attribution in CREDITS.md. The custom edition uses a complete, scored print without chapter text, then draws the new inscriptions over it. The original scene geometry and performance stay fixed.
