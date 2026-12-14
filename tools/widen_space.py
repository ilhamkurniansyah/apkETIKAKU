"""Widen the space glyph in the generated static faces.

Plus Jakarta Sans ships a very narrow word space (170/1000 em). At UI sizes of
13-14 px that renders as about 2 px, so adjacent words read as one. 250/1000 em
is the usual value for a text face at these sizes.
"""

from pathlib import Path

from fontTools.ttLib import TTFont

ROOT = Path(__file__).resolve().parent.parent
FONTS = ROOT / "resources" / "fonts"

SPACE_ADVANCE = 252

for name in ("Regular", "Medium", "SemiBold", "Bold", "ExtraBold"):
    path = FONTS / f"PlusJakartaSans-{name}.ttf"
    font = TTFont(path)
    metrics = font["hmtx"].metrics
    advance, bearing = metrics["space"]
    metrics["space"] = (SPACE_ADVANCE, bearing)
    font.save(path)
    print(f"{path.name}: space {advance} -> {SPACE_ADVANCE}")