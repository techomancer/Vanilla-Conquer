#!/usr/bin/env python3
"""Draw IRIX desktop icons as SVG, for ttr's tools/svg2fti.py: convex
polygons only (IRIX fills those reliably), in colours of the FTI palette
(IRIX's 16 standard colours and their 50/50 mixes), in an oblique view.

    cd irix/icons && python3 mkicons.py . vanillatd vanillara
    python3 ~/gits/ttr/tools/svg2fti.py vanillatd.svg > vanillatd.fti
    python3 ~/gits/ttr/tools/svg2fti.py vanillara.svg > vanillara.fti

The same parts draw chocolate-doom's and tyrquake's icons (names
chocolate-doom and tyrquake; those live in their own repositories as
irix/chocolate-doom.svg and irix/quake1.svg).
"""
import math
import sys

# FTI palette colours used here (exact entries, so svg2fti keeps them).
BLACK = '#000000'
DARK = '#2a2a2a'
GREY = '#555555'
MID = '#7f7f7f'
LIGHT = '#aaaaaa'
SILVER = '#d4d4d4'
WHITE = '#ffffff'
RED = '#ff0000'
RED2 = '#aa2a2a'
RED3 = '#7f0000'
PINK = '#ff7f7f'
ORANGE = '#ff7f00'
GOLD = '#e2b838'
YELLOW = '#ffff00'
CREAM = '#ffff7f'
CHOC_L = '#b86338'
CHOC = '#9b4747'
CHOC_D = '#633838'
BONE = '#c6c69b'
BONE_D = '#9b9b71'
STONE_L = '#9b9b71'
STONE = '#717146'
STONE_D = '#47471c'
G1 = '#7fff7f'
G2 = '#55d455'
G3 = '#2aaa2a'
G4 = '#007f00'
G5 = '#1c4747'
MINT = '#b8e2b8'
EARTH = '#8d6363'
EARTH_D = '#633838'


class Icon:
    def __init__(self, title):
        self.title = title
        self.items = []

    def poly(self, pts, fill):
        self.items.append((fill, pts))

    def rect(self, x, y, w, h, fill):
        self.poly([(x, y), (x + w, y), (x + w, y + h), (x, y + h)], fill)

    def strip(self, a, b, fill):
        """Quads between two polylines of equal length (a ribbon)."""
        for i in range(len(a) - 1):
            self.poly([a[i], a[i + 1], b[i + 1], b[i]], fill)

    def svg(self, comment):
        out = ['<?xml version="1.0" encoding="UTF-8"?>',
               '<!-- %s -->' % comment,
               '<svg xmlns="http://www.w3.org/2000/svg" width="100" height="100" '
               'viewBox="0 0 100 100">',
               '  <title>%s</title>' % self.title]
        for fill, pts in self.items:
            out.append('  <polygon points="%s" fill="%s"/>' % (
                ' '.join('%g,%g' % (round(x, 2), round(y, 2)) for x, y in pts), fill))
        out.append('</svg>')
        return '\n'.join(out) + '\n'


def ellipse(cx, cy, rx, ry, a0=0, a1=360, n=24):
    pts = []
    for i in range(n + 1):
        a = math.radians(a0 + (a1 - a0) * i / n)
        pts.append((cx + rx * math.cos(a), cy + ry * math.sin(a)))
    return pts


def fan(icon, cx, cy, pts, fill):
    """A convex shape around a centre as one polygon."""
    icon.poly(pts, fill)


# Oblique view: depth goes up and to the right.
DX, DY = 9, -7


def box(icon, x, y, w, h, front, side, top, d=1.0):
    dx, dy = DX * d, DY * d
    icon.poly([(x + w, y), (x + w + dx, y + dy), (x + w + dx, y + h + dy), (x + w, y + h)], side)
    icon.poly([(x, y), (x + dx, y + dy), (x + w + dx, y + dy), (x + w, y)], top)
    icon.rect(x, y, w, h, front)


def bevel(icon, x, y, w, h, b, face, lit, shade):
    """A raised square: lit top and left edges, shaded bottom and right."""
    icon.poly([(x, y), (x + w, y), (x + w - b, y + b), (x + b, y + b)], lit)
    icon.poly([(x, y), (x + b, y + b), (x + b, y + h - b), (x, y + h)], lit)
    icon.poly([(x + w, y), (x + w, y + h), (x + w - b, y + h - b), (x + w - b, y + b)], shade)
    icon.poly([(x, y + h), (x + b, y + h - b), (x + w - b, y + h - b), (x + w, y + h)], shade)
    icon.rect(x + b, y + b, w - 2 * b, h - 2 * b, face)


def horn(icon, base_x, base_y, direction, fill, shade):
    """A curved, tapering horn growing up and outwards from (base_x, base_y)."""
    left, right = [], []
    n = 7
    for i in range(n + 1):
        t = i / float(n)
        # centre line: up, curving outwards, the tip hooking up again
        cx = base_x + direction * (9 * t + 7 * t * t)
        cy = base_y - 22 * t + 9 * t * t * t
        wdt = 7.5 * (1 - t) + 0.4
        # normal of the curve, roughly
        left.append((cx - direction * wdt * 0.55, cy - wdt * 0.85))
        right.append((cx + direction * wdt * 0.55, cy + wdt * 0.85))
    icon.strip(left, right, fill)
    shade_l = [((l[0] + r[0]) / 2, (l[1] + r[1]) / 2) for l, r in zip(left, right)]
    icon.strip(shade_l, right, shade)


def chocolate_doom():
    ic = Icon('Chocolate Doom')
    x, y, w = 27, 22, 42
    # the bar: two columns of squares, the lower half in its wrapper
    horn(ic, x + 8 + DX * 0.6, y + DY * 0.6, -1, BONE, BONE_D)
    horn(ic, x + w - 6 + DX * 0.6, y + DY * 0.6, 1, BONE, BONE_D)
    box(ic, x, y, w, 70, CHOC_D, DARK, CHOC)
    cell = w / 2.0
    for r in range(2):
        for c in range(2):
            bevel(ic, x + c * cell + 1.5, y + r * 17 + 1.5, cell - 3, 14, 2.6,
                  CHOC_D, CHOC, DARK)
    # eyes: slanted, glowing, a frown between them
    ic.poly([(x + 4.5, y + 7), (x + 17, y + 10.5), (x + 15.5, y + 14), (x + 6, y + 12)], RED3)
    ic.poly([(x + w - 4.5, y + 7), (x + w - 17, y + 10.5), (x + w - 15.5, y + 14),
             (x + w - 6, y + 12)], RED3)
    ic.poly([(x + 6.5, y + 8.6), (x + 15.5, y + 11.2), (x + 14.5, y + 12.8), (x + 7.5, y + 11)], RED)
    ic.poly([(x + w - 6.5, y + 8.6), (x + w - 15.5, y + 11.2), (x + w - 14.5, y + 12.8),
             (x + w - 7.5, y + 11)], RED)
    ic.poly([(x + 9, y + 9.5), (x + 12, y + 10.4), (x + 11.5, y + 11.5), (x + 9.3, y + 10.9)], CREAM)
    ic.poly([(x + w - 9, y + 9.5), (x + w - 12, y + 10.4), (x + w - 11.5, y + 11.5),
             (x + w - 9.3, y + 10.9)], CREAM)
    # a fanged grin across the second row
    gy = y + 23
    ic.poly([(x + 5, gy), (x + w - 5, gy), (x + w - 9, gy + 7), (x + 9, gy + 7)], DARK)
    for i in range(5):
        fx = x + 8 + i * 6.5
        ic.poly([(fx, gy), (fx + 4, gy), (fx + 2, gy + (4.5 if i % 2 == 0 else 3))], BONE)
    ic.poly([(x + 13, gy + 7), (x + 15, gy + 3.5), (x + 17, gy + 7)], BONE)
    ic.poly([(x + w - 17, gy + 7), (x + w - 15, gy + 3.5), (x + w - 13, gy + 7)], BONE)
    # foil peeking out above the wrapper: silver teeth
    fy = y + 36
    ic.poly([(x, fy + 4), (x + w, fy + 4), (x + w + DX * 0.5, fy + 4 + DY * 0.5),
             (x + w + DX, fy + 4 + DY), (x + w + DX, fy + 8 + DY), (x + w, fy + 8),
             (x, fy + 8)], SILVER)
    for i in range(7):
        tx = x + i * 6
        ic.poly([(tx, fy + 4.2), (tx + 3, fy + 0.5), (tx + 6, fy + 4.2)], SILVER)
    ic.poly([(x + w, fy + 4), (x + w + DX, fy + 4 + DY), (x + w + DX, fy + 8 + DY), (x + w, fy + 8)],
            LIGHT)
    # the wrapper
    wy = fy + 7
    wh = y + 70 - wy + 1
    box(ic, x - 1, wy, w + 2, wh, RED2, RED3, RED, d=1.0)
    ic.rect(x - 1, wy + 10, w + 2, 9, GOLD)
    ic.poly([(x + w + 1, wy + 10), (x + w + 1 + DX, wy + 10 + DY), (x + w + 1 + DX, wy + 19 + DY),
             (x + w + 1, wy + 19)], ORANGE)
    # a few dark "letters" on the band
    for i in range(5):
        ic.rect(x + 4 + i * 7.5, wy + 12.5, 5, 4, RED3)
    ic.poly([(x + 2, wy + 2), (x + 6, wy + 2), (x + 3, wy + 9), (x + 1, wy + 9)], PINK)
    return ic


def rune_stone():
    ic = Icon('TyrQuake')
    # a stone slab with a round top, a riveted iron band, a glowing rune
    x, y, w, h = 26, 16, 44, 74
    r = w / 2.0
    cx = x + r
    top = ellipse(cx, y + r, r, r, 180, 360, 16)
    topd = [(px + DX, py + DY) for px, py in top]
    # side and back first
    ic.poly([(x + w, y + r), (x + w + DX, y + r + DY), (x + w + DX, y + h + DY), (x + w, y + h)],
            STONE_D)
    for i in range(len(top) - 1):
        ic.poly([top[i], topd[i], topd[i + 1], top[i + 1]],
                STONE_L if top[i][0] < cx + r * 0.3 else STONE_D)
    ic.poly(top + [(x + w, y + h), (x, y + h)], STONE)
    # chips and cracks
    ic.poly([(x + 5, y + 30), (x + 9, y + 27), (x + 10, y + 34)], STONE_D)
    ic.poly([(x + w - 7, y + 20), (x + w - 3, y + 24), (x + w - 8, y + 26)], STONE_D)
    ic.poly([(x + 3, y + 52), (x + 7, y + 50), (x + 6, y + 57)], STONE_L)
    # the rune: a stave with a hooked branch and a diamond, glowing
    def stroke(p, q, wdt, fill):
        dx, dy = q[0] - p[0], q[1] - p[1]
        n = math.hypot(dx, dy)
        ox, oy = -dy / n * wdt / 2, dx / n * wdt / 2
        ic.poly([(p[0] + ox, p[1] + oy), (q[0] + ox, q[1] + oy),
                 (q[0] - ox, q[1] - oy), (p[0] - ox, p[1] - oy)], fill)
    lines = [((cx, y + 12), (cx, y + 58)),
             ((cx, y + 22), (cx + 12, y + 14)),
             ((cx, y + 22), (cx - 12, y + 14)),
             ((cx, y + 40), (cx + 11, y + 50)),
             ((cx, y + 40), (cx - 11, y + 50))]
    for p, q in lines:
        stroke(p, q, 7.5, RED3)
    for p, q in lines:
        stroke(p, q, 4.5, ORANGE)
    for p, q in lines:
        stroke(p, q, 1.8, CREAM)
    dmd = [(cx, y + 27), (cx + 5, y + 32), (cx, y + 37), (cx - 5, y + 32)]
    ic.poly(dmd, ORANGE)
    ic.poly([(cx, y + 29.5), (cx + 2.5, y + 32), (cx, y + 34.5), (cx - 2.5, y + 32)], CREAM)
    # the iron band near the foot, with rivets
    by = y + 62
    box(ic, x - 2, by, w + 4, 9, GREY, DARK, MID, d=1.0)
    ic.rect(x - 2, by, w + 4, 2, LIGHT)
    for i in range(5):
        rx = x + 2 + i * 10
        ic.poly(ellipse(rx + 1.5, by + 5.2, 1.8, 1.8, 0, 360, 8), SILVER)
    # its shadow on the ground
    ic.poly([(x - 4, y + h), (x + w + 4, y + h), (x + w + 16, y + h + DY + 3),
             (x + w + 14, y + h + 4), (x - 2, y + h + 4)], DARK)
    ic.items.insert(0, ic.items.pop())
    return ic


def crystal(ic, bx, by, wdt, hgt, lean, light, dark, edge):
    """A pointed crystal standing at (bx, by): two facets and a lit edge."""
    tipx = bx + lean
    tipy = by - hgt
    sh = hgt * 0.78
    l = (bx - wdt / 2.0, by)
    r = (bx + wdt / 2.0, by)
    m = (bx + wdt * 0.1, by + 2)
    lt = (l[0] + lean * 0.78, by - sh)
    rt = (r[0] + lean * 0.78, by - sh)
    mt = (m[0] + lean * 0.78, by - sh + 1.5)
    ic.poly([l, lt, (tipx, tipy), mt, m], light)
    ic.poly([m, mt, (tipx, tipy), rt, r], dark)
    ic.poly([mt, (tipx, tipy), (mt[0] + 0.9, mt[1] - 0.5)], edge)
    ic.poly([m, mt, (mt[0] + 1.2, mt[1]), (m[0] + 1.2, m[1])], edge)


def tiberium():
    ic = Icon('Vanilla Conquer: Tiberian Dawn')
    # a rocky mound with a cluster of green crystals
    ic.poly([(14, 84), (24, 74), (76, 72), (90, 82), (84, 90), (20, 91)], EARTH_D)
    ic.poly([(20, 80), (30, 74), (70, 73), (82, 80), (72, 84), (28, 85)], EARTH)
    crystal(ic, 30, 80, 13, 34, -6, G2, G4, G1)
    crystal(ic, 70, 79, 13, 36, 7, G2, G4, G1)
    crystal(ic, 41, 80, 15, 52, -2, G1, G3, MINT)
    crystal(ic, 60, 80, 14, 46, 4, G2, G3, G1)
    crystal(ic, 51, 83, 17, 68, 1, G1, G3, WHITE)
    crystal(ic, 36, 86, 9, 18, -5, G2, G4, G1)
    crystal(ic, 64, 87, 9, 15, 5, G2, G4, G1)
    # sparkles
    for sx, sy, s in ((49, 22, 3.5), (76, 40, 2.5), (24, 50, 2.5)):
        ic.poly([(sx, sy - s * 2), (sx + s * 0.5, sy), (sx, sy + s * 2), (sx - s * 0.5, sy)], WHITE)
        ic.poly([(sx - s * 2, sy), (sx, sy - s * 0.5), (sx + s * 2, sy), (sx, sy + s * 0.5)], WHITE)
    return ic


def beacon():
    ic = Icon('Vanilla Conquer: Red Alert')
    cx, base = 50, 74
    # light beams to both sides
    ic.poly([(cx - 10, 50), (3, 38), (3, 56)], PINK)
    ic.poly([(cx + 10, 50), (97, 40), (97, 58)], PINK)
    ic.poly([(cx - 10, 50), (10, 44), (10, 52)], CREAM)
    ic.poly([(cx + 10, 50), (90, 46), (90, 54)], CREAM)
    # the base: a short grey cylinder
    rx, ry = 24, 6
    ic.poly(ellipse(cx, base + 12, rx, ry, 0, 180, 12) + [(cx - rx, base), (cx + rx, base)], GREY)
    ic.poly(ellipse(cx, base + 12, rx, ry, 0, 90, 6) + [(cx, base), (cx + rx, base)], DARK)
    ic.rect(cx - rx, base, rx * 2, 12, MID)
    ic.rect(cx - rx, base, rx * 0.6, 12, LIGHT)
    ic.rect(cx + rx * 0.5, base, rx * 0.5, 12, GREY)
    ic.poly(ellipse(cx, base, rx, ry, 0, 360, 16), SILVER)
    ic.poly(ellipse(cx, base, rx - 4, ry - 1.5, 0, 360, 16), LIGHT)
    # the dome: red glass over a bright lamp
    dr = 20
    dome = ellipse(cx, base - 2, dr, dr * 1.6, 180, 360, 14)
    ic.poly(dome + [(cx + dr, base), (cx - dr, base)], RED2)
    ic.poly(ellipse(cx, base - 2, dr * 0.7, dr * 1.5, 180, 360, 12) + [(cx + dr * 0.7, base), (cx - dr * 0.7, base)], RED)
    ic.poly([(cx - 6, base - 8), (cx + 6, base - 8), (cx + 4, base - 32), (cx - 4, base - 32)], ORANGE)
    ic.poly([(cx - 3, base - 10), (cx + 3, base - 10), (cx + 2, base - 28), (cx - 2, base - 28)], CREAM)
    ic.poly(ellipse(cx, base - 2, dr, dr * 1.6, 270, 360, 6) + [(cx, base - 2)], RED3)
    # the cage over the dome
    for k in (-0.55, 0, 0.55):
        x0 = cx + k * dr
        hgt = dr * 1.6 * math.sqrt(max(0.0, 1 - k * k))
        ic.poly([(x0 - 1, base), (x0 + 1, base), (x0 + 1, base - 2 - hgt), (x0 - 1, base - 2 - hgt)], GREY)
    ic.poly(ellipse(cx, base - 3 - dr * 1.6, 3, 2.2, 0, 360, 8), GREY)
    # a glint
    ic.poly([(cx - 13, base - 16), (cx - 10, base - 28), (cx - 7.5, base - 27), (cx - 10.5, base - 15)], PINK)
    return ic


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else '.'
    wanted = sys.argv[2:]
    icons = [
        ('chocolate-doom', chocolate_doom(),
         'Chocolate Doom: a chocolate bar with horns, glowing eyes and fangs, half in its wrapper'),
        ('tyrquake', rune_stone(),
         'TyrQuake: a standing stone with a glowing rune and an iron band'),
        ('vanillatd', tiberium(), 'Vanilla Conquer, Tiberian Dawn: a cluster of green crystals'),
        ('vanillara', beacon(), 'Vanilla Conquer, Red Alert: a red alarm beacon'),
    ]
    for name, ic, comment in icons:
        if wanted and name not in wanted:
            continue
        with open('%s/%s.svg' % (out, name), 'w') as f:
            f.write(ic.svg(comment + '. Convex polygons in IRIX FTI palette colours only, '
                           'for ttr/tools/svg2fti.py.'))


if __name__ == '__main__':
    main()
