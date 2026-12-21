"""The two title arrangements of Six Realms of Rebirth, in 2048 x 858 coordinates."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont, ImageFilter

WINDOWS = (
    (4.06, 4.99, 6.88, 7.72), (12.42, 13.55, 16.47, 17.61),
    (21.24, 22.34, 25.51, 26.72), (30.62, 31.61, 34.05, 35.21),
    (37.67, 38.78, 41.49, 42.64), (45.15, 46.32, 49.94, 51.12),
    (54.63, 55.54, 56.83, 57.57),
)
REALMS = {
    "zh": ("天道", "阿修罗道", "人间道", "畜生道", "饿鬼道", "地狱道", "六道轮回"),
    "en": ("HEAVEN", "ASURAS", "HUMANS", "ANIMALS", "HUNGRY GHOSTS", "HELL", "SIX REALMS"),
}
PAPER, GOLD = (255, 243, 211, 255), (248, 205, 137, 255)


def face(lang, size, secondary, path):
    if path:
        return ImageFont.truetype(str(path), size)
    family, index = ("Songti", 1 if secondary else 6) if lang == "zh" else ("Baskerville", 2 if secondary else 4)
    apple = Path("/System/Library/Fonts/Supplemental") / (family + ".ttc")
    if apple.is_file():
        return ImageFont.truetype(str(apple), size, index=index)
    if lang == "zh":
        for name in ("NotoSerifCJK-Regular.ttc", "NotoSansCJK-Regular.ttc"):
            font = Path("/usr/share/fonts/opentype/noto") / name
            if font.is_file():
                return ImageFont.truetype(str(font), size, index=2)
    else:
        for name in ("DejaVuSerif.ttf", "LiberationSerif-Regular.ttf"):
            try:
                return ImageFont.truetype(name, size)
            except OSError:
                continue
    raise ValueError("Install a suitable typeface or supply --font with an OpenType or TrueType font.")


def column(draw, line, x, size, step, color, path, note):
    font = face("zh", size, note, path)
    for i, char in enumerate(line):
        y = 280 + (i - (len(line)-1) / 2) * step
        left, top, right, bottom = font.getbbox(char)
        draw.text((x-(left+right)/2, y-(top+bottom)/2), char, font=font, fill=color)


def cartouche(lang, i, line, path=None):
    name = REALMS[lang][i]
    mask = Image.new("RGBA", (394, 560) if lang == "zh" else (920, 304))
    ink = ImageDraw.Draw(mask)
    if lang == "zh":
        origin = (0, 130)
        cx = 172 if i == 6 else 210
        column(ink, name, cx+30, 63, 79, PAPER, path, False)
        step = min(47, 392 / len(line))
        column(ink, line, cx-45, min(34, int(step*.86)), step, GOLD, path, True)
        ink.line((cx-13, 154, cx-13, 406), fill=(210, 165, 100, 164))
        for y in (154, 406):
            ink.polygon([(cx-13,y-4),(cx-11,y),(cx-13,y+4),(cx-15,y)], fill=GOLD)
    else:
        origin = (0, 14 if i == 6 else 258)
        ink.text((112, 132), name, font=face(lang, 54, False, path), anchor="ls", fill=PAPER)
        size = 38
        font = face(lang, size, True, path)
        while font.getlength(line) > 740 and size > 18:
            size -= 1
            font = face(lang, size, True, path)
        if font.getlength(line) > 740:
            raise ValueError("Shorten the verse to fit the frame.")
        ink.text((112, 204), line, font=font, anchor="ls", fill=GOLD)
        ink.line((112, 152, 270, 152), fill=(210, 165, 100, 194))
    alpha = mask.getchannel("A")
    canvas = Image.new("RGBA", mask.size)
    for radius, gain in ((26, 5), (3, 2)):
        shade = Image.new("RGBA", mask.size, (13, 11, 9, 0))
        shade.putalpha(alpha.filter(ImageFilter.GaussianBlur(radius)).point(lambda x: min(165, x * gain)))
        canvas.alpha_composite(shade)
    canvas.alpha_composite(mask)
    return canvas, origin
