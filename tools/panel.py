"""Acousticz: the ordered parameter list (ids and order are permanent once released) and the pages it sits on.

    python tools/panel.py        writes src/gp_params.h and refreshes plugin.json
"""
import os
import pathlib
import sys

root = pathlib.Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / "tools"))
import gz_contract as C  # noqa: E402
import gz_guitar_panel as GP  # noqa: E402
from gz_contract import add, choice, col, page, params, pages  # noqa: E402,F401

NAME, VERSION, UID = "Acousticz", "0.2.0", "Acsz"
DESCRIPTION = (
    "Acoustic guitar, played by chords. Eight chord pads, a touch strip over the drawn strings, a strum sequencer, a "
    "six-string picking sequencer and a song lane do the hard part; the strings are a physical model (no samples) with "
    "real chord shapes in ten tunings, six or twelve strings, palm muting, slides, squeaks and hammer-ons. Fourteen "
    "bodies from Dreadnought, Jumbo, Parlor and Classical to Banjo, Resonator, Oil Drum, Tea Kettle and Icebox."
)
BODIES = ["Dreadnought", "Jumbo", "Parlor", "Classical", "Archtop", "Resonator", "Banjo", "Cigar Box", "Ukulele", "Glass", "Oil Drum",
          "Barn Door", "Tea Kettle", "Icebox"]

GP.play(["body", "palm", "room", "volume"], [("STROKE", ["speed", "pickpos", "edge", "sustain"]), ("FEEL", ["key", "voicing", "swing", "human"])])
GP.sequencers([(7, 0), (2, 0), (4, 1), (0, 0), (9, 1), (11, 1), (7, 7), (2, 6)])
GP.strings(1, "Bow", 0)
page("BODY")
col("BODY")
choice("body", "Body", BODIES, 0)
add("size", "Body Size", 50)
add("ring", "Body Ring", 50)
add("amount", "Body Amount", 85)
col("MICROPHONE")
add("mic", "Mic Place", 45)
add("low", "Low", 0, -12, 12, "dB", dec=1)
add("high", "High", 0, -12, 12, "dB", dec=1)
add("width", "Width", 100, 0, 200)
col("ROOM")
add("room", "Room", 18)
add("rsize", "Room Size", 40)
add("rtone", "Room Tone", 55)
GP.hands()
SOUND = GP.shown()
GP.keyboard()                                                         # stays last: see gz_guitar.h, bz_bass.h
ID = C.finish()
TABS = [("PLAY", 0, 0), ("KNOBS", 0, 1), ("STRUM", 1, 0), ("PICK", 1, 1), ("SONG", 1, 2), ("CHORDS", 1, 3), ("STRINGS", 2, 0), ("BODY", 3, 0), ("HAND", 4, 0)]

# ---- the look: a spruce top between rosewood cheeks, ebony knobs with brass collars ------------------------------------------
THEMES = {"": dict(                                                              # natural (owner's photo): honey spruce, tortoise pickguard, rosewood sides
    ground="spruce", panel=(244, 190, 112), ink=(46, 24, 14), soft=(84, 48, 26), rule=(170, 118, 66), frame=(104, 62, 36),
    tab=(66, 24, 18), tabtext=(252, 236, 206), accent=(150, 44, 28), warm=(252, 236, 206), focus=(230, 140, 50),
    knob=(30, 22, 20), knob_cap=(46, 35, 31), collar=(216, 176, 98), pointer=(252, 240, 214), bezel=(40, 22, 18), screw=(208, 168, 96),
    cheek=((24, 13, 11), (48, 25, 19), (78, 44, 32)), cheek_coat=0.12, piping=(246, 234, 206), panel_rough=0.42, panel_coat=0.18, exposure=0.70, top_rough=0.32, top_coat=0.35,
    key_a=(62, 34, 27), key_b=(92, 54, 41), key_pad=(66, 32, 25), key_on=(255, 184, 76), key_ink=(252, 238, 212), key_soft=(186, 148, 118), key_on_ink=(50, 24, 12),
    key_pad_on=(188, 66, 32), pad_ink=(255, 240, 214), string=(206, 146, 84), mark=(246, 234, 208), finger=(240, 124, 52), pick=((244, 236, 214), (214, 200, 166)),
    guitar=dict(top=("spruce", (242, 180, 100)), board=(((38, 24, 19), (78, 50, 37)), (236, 230, 212), (16, 13, 12), "dot"), guard="plain"),
), "cherry": dict(                                                  # cherry sunburst (owner's photo): cream binding, flowered pickguard, mahogany sides
    ground="burst", burst=((92, 10, 10), (134, 14, 12), (178, 26, 14), (220, 74, 22), (242, 120, 34), (250, 144, 46)), flame=0.0,
    panel=(248, 150, 52), ink=(44, 10, 6), soft=(72, 18, 8), ink_light=(255, 238, 208), rule=(250, 214, 160), frame=(252, 236, 204),
    tab=(250, 238, 210), tabtext=(84, 22, 16), accent=(255, 214, 130), warm=(255, 234, 202), focus=(255, 206, 110),
    knob=(38, 20, 16), knob_cap=(54, 30, 24), collar=(226, 184, 102), pointer=(255, 242, 216), bezel=(244, 228, 194), screw=(218, 180, 108),
    cheek=((40, 12, 10), (76, 26, 18), (112, 46, 30)), cheek_coat=0.12, piping=(248, 234, 202), panel_rough=0.36, panel_coat=0.18, exposure=0.84,
    top_rough=0.24, top_coat=0.5,
    key_a=(62, 30, 22), key_b=(94, 48, 34), key_pad=(56, 24, 18), key_on=(255, 196, 84), key_ink=(255, 238, 210), key_soft=(186, 142, 116), key_on_ink=(60, 20, 8),
    key_pad_on=(204, 40, 26), pad_ink=(255, 240, 214), string=(206, 146, 84), mark=(246, 234, 208), finger=(255, 190, 76), pick=((236, 222, 190), (206, 178, 132)),
    guitar=dict(top=("burst", (248, 150, 52)), board=(((40, 22, 16), (88, 52, 34)), (236, 228, 206), (18, 12, 10), "parallelogram"), guard="flowers"),
)}
THEME = THEMES[os.environ.get("GZ_LOOK", "")]
TILE_ACCENT = "#ffe8502c"
SUBTITLE = {
    "PLAY": "touch a chord, or brush the strings", "KNOBS": "how it plays, how it sounds", "STRUM": "sixteen steps for the strumming hand", "PICK": "a picking pattern, string by string",
    "SONG": "up to eight chords, in turn", "CHORDS": "the eight chords on the pads", "STRINGS": "what the strings are, and what plucks them",
    "BODY": "the box they are strung on", "HAND": "keys, fretting, feel",
}
SHORT = {
    "slen": "Steps", "srate": "Rate", "plen": "Steps", "prate": "Rate", "songlen": "Steps", "bars": "Each Chord", "strings": "Strings", "age": "Age",
    "edge": "Edge", "pickpos": "Place", "scrape": "Noise", "palm": "Palm", "squeak": "Squeaks", "bar": "Slide Bar", "size": "Size", "ring": "Ring",
    "amount": "Amount", "mic": "Place", "rsize": "Size", "rtone": "Tone", "speed": "Speed", "upstroke": "Up Level", "bend": "Bend", "vrate": "Vib Rate",
    "twelve": "Courses", "room": "Room",
}
for _k in range(1, 9):
    SHORT["c%dt" % _k] = "Type %d" % _k
SCENES = {"BODY": ("THE BODY", ["Fourteen, from Dreadnought", "to Icebox."])}
NOTES = {}
SCENE_PARAM = {"BODY": [("body", "bodies.png", 14, 0, 450)]}
PROGRAM_KNOBS = [["play", "strumpat", "pickpat", "song"], ["body", "palm", "room", "volume"], ["speed", "pickpos", "edge", "sustain"], ["key", "voicing", "swing", "human"]]


def pickguard(P, im, flowers):
    """A dark tortoise plate on the treble side of the hole, plain, or engraved with a vine of blossoms (our own drawing)."""
    import math
    import random
    from PIL import Image, ImageDraw, ImageFilter
    S = P.S
    from gz_geom import ART as K, art
    at = lambda pts: [tuple(v * S for v in art(a, b)) for a, b in pts]
    def smooth(pts, n=24, closed=False):              # a curve through the points
        q = [pts[-1]] + pts + pts[:2] if closed else [pts[0]] + pts + [pts[-1]]
        out = []
        for a, b, c, e in zip(q, q[1:], q[2:], q[3:]):
            for k in range(n):
                t = k / n
                out.append(tuple(.5 * (2 * b[i] + (c[i] - a[i]) * t + (2 * a[i] - 5 * b[i] + 4 * c[i] - e[i]) * t * t + (3 * b[i] - a[i] - 3 * c[i] + e[i]) * t ** 3) for i in (0, 1)))
        return out
    mask = Image.new("L", im.size, 0)
    plain = [(290, 200), (440, 186), (520, 178), (562, 186), (586, 212), (594, 250), (592, 290), (580, 330), (290, 330)]
    shape = smooth(plain if not flowers else [(290, 200), (400, 150), (486, 84), (508, 100), (520, 134), (546, 158), (566, 190), (560, 222), (572, 250), (600, 282), (590, 330), (290, 330)], closed=True)
    ImageDraw.Draw(mask).polygon(at(shape), fill=255)
    mask = mask.filter(ImageFilter.GaussianBlur(1))
    im.paste((60, 8, 4), (3 * S, 5 * S), mask.filter(ImageFilter.GaussianBlur(6 * S)).point(lambda v: int(v * .6)))
    im.paste((250, 234, 202) if flowers else (96, 40, 26), (0, 0), mask)   # its edge
    inner = mask.filter(ImageFilter.MinFilter(13 if flowers else 7))
    rng = random.Random(4)
    plate = Image.new("RGB", im.size, (38, 15, 11))
    pd = ImageDraw.Draw(plate)
    for _ in range(420):                               # tortoise clouds
        (x, y), r = at([(rng.uniform(290, 620), rng.uniform(80, 320))])[0], rng.uniform(3, 13) * S * K
        pd.ellipse((x - r * 1.5, y - r, x + r * 1.5, y + r), fill=rng.choice(((58, 21, 14), (28, 11, 9), (78, 30, 17), (24, 10, 8)) if flowers else ((96, 34, 20), (44, 14, 11), (128, 54, 28), (34, 12, 10), (70, 24, 16))))
    plate = plate.filter(ImageFilter.GaussianBlur((4 if flowers else 2.2) * S * K))
    if not flowers:
        im.paste(plate, (0, 0), inner)
        return
    d = ImageDraw.Draw(plate)
    cream, leaf, rose, gold = (240, 226, 190), (156, 176, 132), (222, 104, 84), (214, 172, 96)
    def stem(pts, w=1.7):
        d.line(at(smooth(pts)), fill=gold, width=int(w * S * K), joint="curve")
    def leaves(x, y, a, r, c=leaf):
        t = [(x + r * u * math.cos(a) - r * .34 * v * math.sin(a), y + r * u * math.sin(a) + r * .34 * v * math.cos(a)) for u, v in
             [(k / 14, math.sin(math.pi * k / 14)) for k in range(15)] + [(k / 14, -math.sin(math.pi * k / 14)) for k in range(14, -1, -1)]]
        d.polygon(at(t), fill=c)
        d.line(at([(x + r * .1 * math.cos(a), y + r * .1 * math.sin(a)), (x + r * .86 * math.cos(a), y + r * .86 * math.sin(a))]), fill=(60, 62, 40), width=max(1, int(.8 * S * K)))
    def flower(x, y, r, c=cream, turn=0.0):
        for k in range(5):
            a = turn + k * math.tau / 5
            t = []
            for q in range(25):
                b = math.pi * (q / 12.0 - 1)
                rr = r * (.52 + .48 * math.cos(b / 2) ** 1.0) * (1 - .10 * math.exp(-(b / .28) ** 2))
                t.append((x + rr * math.cos(a + b * .20), y + rr * math.sin(a + b * .20)))
            d.polygon(at([(x, y)] + t), fill=c)
            d.line(at([(x, y), (x + r * .62 * math.cos(a), y + r * .62 * math.sin(a))]), fill=tuple(int(v * .66) for v in c), width=max(1, int(.9 * S * K)))
        d.ellipse(at([(x - r * .22, y - r * .22), (x + r * .22, y + r * .22)]), fill=gold)
        d.ellipse(at([(x - r * .10, y - r * .10), (x + r * .10, y + r * .10)]), fill=(120, 40, 22))
    stem([(330, 286), (400, 280), (452, 278), (500, 262), (532, 232), (546, 196), (524, 158), (500, 112)], 2.0)
    stem([(500, 262), (540, 268), (572, 288)]); stem([(532, 232), (516, 214), (510, 196)], 1.4); stem([(452, 278), (470, 290), (500, 292)], 1.4)
    for x, y, a, r in ((388, 281, -.7, 17), (408, 281, .5, 15), (436, 279, -.5, 15), (470, 274, -.9, 18), (486, 288, .3, 17), (512, 254, .9, 18), (524, 240, -2.3, 15), (546, 206, 2.6, 17),
                       (545, 186, -.2, 15), (536, 170, 2.9, 16), (518, 146, -.5, 15), (508, 126, 2.7, 13), (548, 272, -.8, 17), (560, 281, .9, 15)):
        leaves(x, y, a, r)
    flower(532, 226, 17, cream, .3); flower(572, 288, 14, rose, .1); flower(504, 110, 12, cream, .8); flower(500, 291, 11, rose, .5); flower(420, 286, 11, cream, .2); flower(549, 178, 10, rose, .9)
    flower(462, 283, 9, cream, .6)
    for x, y in ((516, 186), (556, 252), (384, 290), (520, 284), (538, 290)):
        d.ellipse(at([(x - 2.6, y - 2.6), (x + 2.6, y + 2.6)]), fill=gold)
    im.paste(plate, (0, 0), inner)


def guitar_print(P):
    """The top behind the strings: spruce, a rosette round the sound hole, the fretboard."""
    import math
    from PIL import Image, ImageDraw, ImageFilter
    import gz_geom as G
    import gz_fretboard
    S, (x0, y0, x1, y1) = P.S, G.STAGE
    w, h = (x1 - x0) * S, (y1 - y0) * S
    look = THEME["guitar"]
    im = P.ground(*look["top"], w, h, seed=31, edge=(-400, -30, w / S + 12, h / S + 14))
    pickguard(P, im, look["guard"] == "flowers")
    d = ImageDraw.Draw(im)
    cx, cy = HOLE[0] - x0, HOLE[1] - y0
    def ring(r0, r1, c):
        d.ellipse([(cx - r1) * S, (cy - r1) * S, (cx + r1) * S, (cy + r1) * S], outline=c, width=max(1, int((r1 - r0) * S)))
    R = HOLE[2]
    for a, b, c in ((3, 5, (70, 22, 14)), (5, 9, (250, 236, 206)), (9, 11, (50, 16, 12)), (14, 17, (250, 236, 206)), (17, 18, (90, 24, 14))):
        ring(R + a * G.ART, R + b * G.ART, c)
    d.ellipse([(cx - R) * S, (cy - R) * S, (cx + R) * S, (cy + R) * S], fill=(20, 11, 8))
    gz_fretboard.board(P, im, *look["board"])
    im.save(P.os.path.join(P.OUT, "guitar.png"))


HOLE = (835, 352, 134)                                 # the sound hole: centre and radius, screen pixels


def hardware(k):
    """Bridge, saddle and pins, and the hole's edge (called by gz_render.py inside Blender)."""
    G, Z, slab, wx, wy = k["G"], k["Z"], k["slab"], k["wx"], k["wy"]
    ebony = k["wood"]("Bridge", (22, 13, 10), (44, 27, 20), (74, 47, 34))
    slab("Bridge", G.BRIDGE - 34, G.STAGE[1] + 14, G.BRIDGE + 42, G.STAGE[3] - 14, Z + 0.09, 0.10, ebony, 0.030, 6)
    slab("Saddle", G.BRIDGE - 12, G.STAGE[1] + 22, G.BRIDGE - 1, G.STAGE[3] - 22, Z + 0.14, 0.09, k["bone"], 0.016, 4)
    pin = k["material"]("Pin", k["srgb"]((238, 228, 204)), 0.0, 0.35, 0.3)
    for y in G.STRING_Y:
        k["lathe"]("Pin", wx(G.BRIDGE + 20), wy(y, Z + 0.09), Z + 0.08, [(0, .085, 0), (.06, .085, 0), (.095, .066, 0), (.11, .01, 0)], pin, seg=40)


if __name__ == "__main__":
    C.write(root, VERSION, UID, DESCRIPTION, SOUND)
