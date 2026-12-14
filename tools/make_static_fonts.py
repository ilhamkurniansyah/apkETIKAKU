"""Instantiate static weights from the Plus Jakarta Sans variable font.

Qt Widgets resolves one family with several weights, so the variable axis is
baked into separate files at the weights the UI uses and every file is renamed
to the same family with its own subfamily, the way a normal font family ships.
"""
from pathlib import Path

from fontTools.ttLib import TTFont
from fontTools.varLib.instancer import instantiateVariableFont

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "resources" / "fonts" / "PlusJakartaSans-Variable.ttf"
OUT = ROOT / "resources" / "fonts"

FAMILY = "Plus Jakarta Sans"
WEIGHTS = {
    "Regular": 400,
    "Medium": 500,
    "SemiBold": 600,
    "Bold": 700,
    "ExtraBold": 800,
}


def set_name(font, string_id, value):
    table = font["name"]
    table.removeNames(nameID=string_id)
    table.setName(value, string_id, 3, 1, 0x409)
    table.setName(value, string_id, 1, 0, 0)


for name, weight in WEIGHTS.items():
    font = TTFont(SRC)
    instantiateVariableFont(font, {"wght": weight}, inplace=True, updateFontNames=False)
    postscript = f"PlusJakartaSans-{name}"
    set_name(font, 1, FAMILY)
    set_name(font, 2, name)
    set_name(font, 4, f"{FAMILY} {name}")
    set_name(font, 6, postscript)
    set_name(font, 16, FAMILY)
    set_name(font, 17, name)
    os2 = font["OS/2"]
    os2.usWeightClass = weight
    if weight >= 700:
        os2.fsSelection = (os2.fsSelection | 0b100000) & ~0b1000000
        font["head"].macStyle = 0b1
    else:
        os2.fsSelection = (os2.fsSelection | 0b1000000) & ~0b100000
        font["head"].macStyle = 0
    target = OUT / f"{postscript}.ttf"
    font.save(target)
    print(f"{target.name} {target.stat().st_size}")