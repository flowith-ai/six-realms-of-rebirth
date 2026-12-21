"""Offline tests of the Six Realms text layer. No renderer is needed."""
import io
import json
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "kit"))
import story


class IntertitleTests(unittest.TestCase):
    def read(self, suffix, text, language="zh"):
        data = text.encode() if isinstance(text, str) else text
        with patch.object(Path, "is_file", return_value=True), \
                patch.object(Path, "open", return_value=io.BytesIO(data)):
            return story.load("verses." + suffix, language)

    def test_original_lines_in_camera_order(self):
        zh = story.load(None, "zh")
        self.assertEqual(zh, ["云开须弥", "罗睺逐日", "万家灯火", "随流浮沉", "饥火难息", "业锁缠身", "生灭"])
        self.assertEqual(story.load(None, "en"), [
            "Clouds part over Meru", "Rahu pursues the sun", "Ten thousand lanterns glow",
            "Adrift on the tide", "Hunger burns without end", "Bound in karma’s chains", "OF REBIRTH"])
        zh[0] = "改动"
        self.assertEqual(story.load(None, "zh")[0], "云开须弥")

    def test_six_lines_add_closing_text(self):
        rows = ["天明", "日落", "灯下", "潮来", "饥止", "苦尽"]
        self.assertEqual(self.read("txt", "\ufeff" + "\r\n".join(rows) + "\r\n"), rows + ["生灭"])
        self.assertEqual(self.read("csv", "A\n" * 6, "en")[-1], "OF REBIRTH")
        self.assertEqual(self.read("json", json.dumps(rows)), rows + ["生灭"])

    def test_bilingual_inputs(self):
        table = 'en,zh\n' + '"Come home, Father",归来\n' * 7
        self.assertEqual(self.read("csv", table), ["归来"]*7)
        self.assertEqual(self.read("csv", table, "en"), ["Come home, Father"]*7)
        lines = [{"en": "A bell", "zh": "梵钟"}]*7
        self.assertEqual(self.read("json", json.dumps(lines)), ["梵钟"]*7)
        self.assertEqual(self.read("json", json.dumps(lines), "en"), ["A bell"]*7)

    def test_dedications(self):
        for lang, mother, father in (("zh", "为母祈安", "回向吾父"), ("en", "FOR MY MOTHER", "FOR MY FATHER")):
            folder = ROOT / "examples"
            self.assertEqual(story.load(folder / f"prayer.{lang}.txt", lang)[-1], mother)
            vows = story.load(folder / "vows.json", lang)
            self.assertEqual(vows, story.load(folder / "vows.csv", lang))
            self.assertEqual(vows[-1], father)

    def test_limits(self):
        for lang, glyph, limit in (("zh", "山", 12), ("en", "a", 40)):
            exact = glyph*limit
            self.assertEqual(self.read("txt", (exact + "\n")*6, lang)[0], exact)
            with self.assertRaises(ValueError):
                self.read("txt", (exact + glyph + "\n")*6, lang)

    def test_invalid_whitespace_and_controls(self):
        for bad in ("", " ", "  ", " 归", "归 ", "回 家", "回\t家", "回\n家", "\x00",
                    "\u00a0", "\u3000", "\u202e", "\u200d", "\u200b", "\u2028"):
            with self.subTest(line=bad), self.assertRaises(ValueError):
                self.read("json", json.dumps(["归"]*6 + [bad]))
        with self.assertRaises(ValueError):
            self.read("txt", "Home\n"*6 + "  ", "en")
        with self.assertRaises(ValueError):
            self.read("csv", 'zh,en\n' + '归,"Come\nhome"\n'*6, "en")

    def test_bad_structure(self):
        for suffix, text in (("txt", "a\n"*5), ("txt", "a\n"*8), ("txt", "a\n"*6 + "\n"),
                             ("json", '{"en": ["Wrong language"]}'), ("json", "[0,1,2,3,4,5]"),
                             ("json", "{broken"), ("csv", "zh,zh\n"+"天,海\n"*6),
                             ("csv", "zh,en\n"+"天\n"*6), ("csv", "en\n"+"Heaven\n"*6)):
            with self.subTest(suffix=suffix, text=text), self.assertRaises(ValueError):
                self.read(suffix, text)

    def test_bad_file(self):
        for path, lang in ((None, "fr"), ("verses.py", "en"), (ROOT, "en")):
            with self.assertRaises(ValueError):
                story.load(path, lang)
        with self.assertRaises(ValueError):
            self.read("txt", b"\xff\xfe")
        with self.assertRaises(ValueError):
            self.read("txt", b"x" * (story.MAX_BYTES + 1))


if __name__ == "__main__":
    unittest.main()
