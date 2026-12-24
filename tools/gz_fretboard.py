"""gz_fretboard.py - the fretboard's part of the guitar picture (Pillow + NumPy), shared by Acousticz and Electricz."""
import numpy as np
from PIL import Image, ImageDraw, ImageFilter

import gz_geom as G


def rosewood(P, w, h, dark=(46, 28, 20), light=(96, 62, 42), seed=5):
    rng = np.random.default_rng(seed)
    y = np.arange(h, dtype=np.float32)[:, None] + 20 * P.noise(rng, h, w, 130, 500)
    band = 0.5 + 0.5 * np.sin(y / 9.0 + 3 * np.sin(y / 41.0))
    v = np.clip(0.45 * band + 1.0 * P.noise(rng, h, w, 4, 150) + 0.6 * P.noise(rng, h, w, 90, 400) + 0.35, 0, 1)
    im = np.array(dark, np.float32) + v[..., None] * (np.array(light, np.float32) - np.array(dark, np.float32))
    im = Image.fromarray(np.clip(im, 0, 255).astype(np.uint8))
    d = ImageDraw.Draw(im)                          # pores
    for _ in range(int(w * h / 900)):
        x, yy, n = rng.integers(0, w), rng.integers(0, h), rng.integers(6, 34)
        d.line((x, yy, x + n, yy), fill=tuple(int(c * 0.62) for c in dark), width=1)
    return im


def board(P, im, colours=((46, 28, 20), (96, 62, 42)), pearl=(232, 226, 206), head=(16, 14, 13), inlay="dot"):
    """Paste the fretboard with its position dots on the guitar picture (S x screen pixels, origin at STAGE)."""
    S, x0, y0 = P.S, G.STAGE[0], G.STAGE[1]
    w, h = (G.NECK_END - x0) * S, (G.STAGE[3] - y0) * S
    wood = rosewood(P, w, h, *colours)
    d = ImageDraw.Draw(wood)
    d.rectangle((0, 0, (G.NUT - 10 - x0) * S, h), fill=head)        # the head's face, left of the nut
    for k, two in ((3, False), (5, False)):
        if inlay == "parallelogram":                                   # split in two on the slant
            a, b = ((G.NUT + G.FRET_W * (k - 1) - x0) + 10) * S, ((G.NUT + G.FRET_W * k - x0) - 10) * S
            t, u, sl = h * .22, h * .78, h * .06
            for y0_, y1_ in ((t, h * .5 - 2.5 * S), (h * .5 + 2.5 * S, u)):
                d.polygon([(a, y0_ + sl), (b, y0_ - sl), (b, y1_ - sl), (a, y1_ + sl)], fill=pearl)
                for j in range(12):
                    yy = y0_ + sl + (y1_ - y0_ - 2 * sl) * (j + .5) / 12.0
                    d.line((a + 2 * S, yy + sl * .6, b - 2 * S, yy - sl * .6), fill=tuple(min(255, c + (7 if j % 2 else -10)) for c in pearl), width=2 * S)
            continue
        if inlay == "trapezoid":
            a, b = ((G.NUT + G.FRET_W * (k - 1) - x0) + 12) * S, ((G.NUT + G.FRET_W * k - x0) - 12) * S
            quad = [(a, h * .20), (b, h * .24), (b, h * .76), (a, h * .80)]
            d.polygon(quad, fill=pearl)
            for j in range(26):                                    # the shimmer of the shell
                yy = h * (.25 + .5 * j / 25.0)
                d.line((a + 2 * S, yy + (j % 3) * S, b - 2 * S, yy - (j % 5) * S), fill=tuple(min(255, c + (6 if j % 2 else -9)) for c in pearl), width=2 * S)
            continue
        cx, cy, r = (G.NUT + G.FRET_W * (k - 0.5) - x0) * S, h / 2.0, 11 * S
        d.ellipse((cx - r, cy - r, cx + r, cy + r), fill=pearl)
        d.arc((cx - r, cy - r, cx + r, cy + r), 200, 20, fill=tuple(min(255, c + 23) for c in pearl), width=S)
    shade = Image.new("L", im.size, 0)
    ImageDraw.Draw(shade).rectangle((0, 0, w + 5 * S, h), fill=130)
    im.paste((10, 6, 4), (0, 0), shade.filter(ImageFilter.GaussianBlur(4 * S)))
    im.paste(wood, (0, 0))
    return im
