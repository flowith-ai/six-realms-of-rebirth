"""Read intertitles for the Six Realms, in camera order.

Six lines accompany Heaven, Asuras, Humans, Animals, Hungry Ghosts and
Hell. An optional seventh line appears at the return to the wheel.
"""
import csv
import io
import json
from pathlib import Path
import unicodedata

DEFAULTS = {
    "zh": ("云开须弥", "罗睺逐日", "万家灯火", "随流浮沉", "饥火难息", "业锁缠身", "生灭"),
    "en": ("Clouds part over Meru", "Rahu pursues the sun", "Ten thousand lanterns glow",
           "Adrift on the tide", "Hunger burns without end", "Bound in karma’s chains",
           "OF REBIRTH"),
}
MAX_BYTES = 64 * 1024


def _read(path):
    if not path.is_file():
        raise ValueError("Choose a local text, CSV or JSON file.")
    with path.open("rb") as stream:
        data = stream.read(MAX_BYTES + 1)
    if len(data) > MAX_BYTES:
        raise ValueError("An intertitle file may be at most 64 KiB.")
    return data.decode("utf-8-sig")


def _csv_lines(text, lang):
    rows = list(csv.reader(io.StringIO(text, newline=""), strict=True))
    if not rows:
        return []
    header = [value.lower() for value in rows[0]]
    if header and all(field in DEFAULTS for field in header):
        if lang not in header or len(set(header)) != len(header):
            raise ValueError("The CSV needs one column for the selected language.")
        rows = rows[1:]
        width, column = len(header), header.index(lang)
    else:
        width, column = 1, 0
    if any(len(row) != width for row in rows):
        raise ValueError("Use a single column or a zh,en header with one field per language.")
    return [row[column] for row in rows]


def _json_lines(text, lang):
    data = json.loads(text)
    if isinstance(data, dict):
        data = data.get(lang)
    if not isinstance(data, list):
        raise ValueError("JSON needs a list of lines for the selected language.")
    return [item.get(lang) if isinstance(item, dict) else item for item in data]


def _validate(value, lang, number):
    label = f"Line {number}"
    if not isinstance(value, str) or not value:
        raise ValueError(f"{label} needs text.")
    value = unicodedata.normalize("NFC", value)
    if not value.isprintable():
        raise ValueError(f"{label} contains a control or invisible character.")
    if value != value.strip() or "  " in value or (lang == "zh" and " " in value):
        raise ValueError(f"{label} has invalid whitespace.")
    limit = 12 if lang == "zh" else 40
    if len(value) > limit:
        raise ValueError(f"{label} exceeds the {limit}-character limit.")
    return value


def load(path, lang):
    """Return seven subtitles from UTF-8 TXT, CSV, JSON or the original score.

    Pass None to use the film's built-in lines. CSV accepts a single column
    or a zh,en header. JSON accepts an array of strings, an array of bilingual
    rows, or an object containing one array per language. Only text is read.
    """
    if lang not in DEFAULTS:
        raise ValueError("Choose zh or en.")
    if path is None:
        return list(DEFAULTS[lang])
    source = Path(path)
    suffix = source.suffix.lower()
    if suffix not in {".txt", ".csv", ".json"}:
        raise ValueError("Choose a .txt, .csv or .json file.")
    text = _read(source)
    try:
        if suffix == ".csv":
            lines = _csv_lines(text, lang)
        elif suffix == ".json":
            lines = _json_lines(text, lang)
        else:
            # Split only on conventional line endings. Other Unicode separators
            # stay visible to validation rather than silently creating new rows.
            lines = text.replace("\r\n", "\n").replace("\r", "\n").split("\n")
            if lines and lines[-1] == "":
                lines.pop()
    except (csv.Error, json.JSONDecodeError, RecursionError) as error:
        raise ValueError("Invalid subtitle file syntax.") from error
    if len(lines) not in (6, 7):
        raise ValueError("Supply six realm lines and an optional seventh dedication.")
    result = [_validate(line, lang, i) for i, line in enumerate(lines, 1)]
    if len(result) == 6:
        result.append(DEFAULTS[lang][-1])
    return result
