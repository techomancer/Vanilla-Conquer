#!/usr/bin/env python3
"""Draw the IRIX desktop icons of vanillatd and vanillara as pixel art SVGs.

    cd irix/icons && python3 mkicons.py
    python3 ~/gits/ttr/tools/svg2fti.py vanillatd.svg > vanillatd.fti
    python3 ~/gits/ttr/tools/svg2fti.py vanillara.svg > vanillara.fti

The shapes are polygons rasterized to a 32 x 32 grid and written as <rect>
runs, the only element svg2fti.py converts.
"""
import math


def svg(name, title, grid, colours, n):
    rows = [r.ljust(n, '.') for r in grid]
    rects = []
    # merge horizontal runs, then identical runs on following rows
    runs = {}
    for y, row in enumerate(rows):
        x = 0
        while x < n:
            c = row[x]
            if c == '.':
                x += 1; continue
            x2 = x
            while x2 < n and row[x2] == c: x2 += 1
            runs.setdefault(y, []).append((x, x2 - x, c))
            x = x2
    used = set()
    for y in sorted(runs):
        for (x, w, c) in runs[y]:
            if (y, x, w, c) in used: continue
            h = 1
            while (x, w, c) in runs.get(y + h, []) and (y + h, x, w, c) not in used:
                used.add((y + h, x, w, c)); h += 1
            rects.append((x, y, w, h, c))
    s = ['<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 %d %d" width="%d" height="%d" shape-rendering="crispEdges">' % (n, n, n * 4, n * 4),
         '  <title>%s</title>' % title]
    for c in colours:
        rs = [r for r in rects if r[4] == c]
        if not rs: continue
        s.append('  <g fill="%s">' % colours[c])
        for x, y, w, h, _ in rs:
            s.append('    <rect x="%d" y="%d" width="%d" height="%d"/>' % (x, y, w, h))
        s.append('  </g>')
    s.append('</svg>')
    open('%s.svg' % name, 'w').write('\n'.join(s) + '\n')


N = 32

def inside(pts, x, y):
    c = False
    for i in range(len(pts)):
        (x1, y1), (x2, y2) = pts[i], pts[(i + 1) % len(pts)]
        if (y1 > y) != (y2 > y) and x < x1 + (y - y1) * (x2 - x1) / (y2 - y1):
            c = not c
    return c

def outline(grid, fill_chars, k):
    g = [list(r) for r in grid]
    for y in range(N):
        for x in range(N):
            if grid[y][x] in fill_chars:
                for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    X, Y = x + dx, y + dy
                    if not (0 <= X < N and 0 <= Y < N) or grid[Y][X] == '.':
                        g[y][x] = k; break
    return [''.join(r) for r in g]

# --- Tiberian Dawn: shards of green crystal growing from a patch of ground.
def shard(bx, by, h, w, tilt):
    # base centre (bx,by), height h, half width w, tilt in radians from vertical
    ax, ay = math.sin(tilt), -math.cos(tilt)          # axis direction (up)
    px, py = -ay, ax                                  # perpendicular (right)
    tip = (bx + ax * h, by + ay * h)
    sh = 0.72 * h                                     # where the point begins
    pts = [(bx - px * w, by - py * w), (bx - px * w + ax * sh, by - py * w + ay * sh), tip,
           (bx + px * w + ax * sh, by + py * w + ay * sh), (bx + px * w, by + py * w)]
    return pts, (bx, by), (px, py)

shards = [shard(8, 24, 15, 4.6, -0.55), shard(24, 24, 16, 4.6, 0.5),
          shard(15.5, 24, 22, 5.6, 0.05)]
td = [['.'] * N for _ in range(N)]
for pts, (bx, by), (px, py) in shards:                # later shards in front
    for y in range(N):
        for x in range(N):
            if inside(pts, x + .5, y + .5):
                d = (x + .5 - bx) * px + (y + .5 - by) * py   # signed distance from axis
                td[y][x] = 'W' if -2.0 < d < -0.6 else ('L' if d < 0 else 'G')
# ground: an ellipse-ish mound under the crystals
for y in range(22, 30):
    for x in range(N):
        if ((x + .5 - 16) / 15.5) ** 2 + ((y + .5 - 23) / 6.5) ** 2 <= 1 and y >= 23 or (y == 22 and 2 <= x <= 29 and td[y][x] == '.' and False):
            if td[y][x] == '.' or y >= 24:
                td[y][x] = 'b' if y == 23 else 'B'
for x, y in ((5, 26), (12, 27), (19, 25), (25, 27), (9, 25), (22, 28), (15, 28)):
    if td[y][x] == 'B': td[y][x] = 'b'
td = outline([''.join(r) for r in td], 'WLG', 'D')
svg('vanillatd', 'Vanilla Conquer: Tiberian Dawn', td,
    {'D': '#145214', 'G': '#22a822', 'L': '#55e655', 'W': '#d9ffd0',
     'b': '#3d2814', 'B': '#7a5230'}, N)

# --- Red Alert: a five-pointed star, each arm lit on its left side.
cx, cy, R, r = 15.5, 16.8, 15.6, 6.6
tips = [-math.pi / 2 + i * 2 * math.pi / 5 for i in range(5)]
pts = []
for i in range(10):
    a = -math.pi / 2 + i * math.pi / 5
    rad = R if i % 2 == 0 else r
    pts.append((cx + rad * math.cos(a), cy + rad * math.sin(a)))
ra = []
for y in range(N):
    row = ''
    for x in range(N):
        X, Y = x + .5, y + .5
        if not inside(pts, X, Y):
            row += '.'; continue
        a = math.atan2(Y - cy, X - cx)
        diffs = [math.atan2(math.sin(a - t), math.cos(a - t)) for t in tips]
        d = min(diffs, key=abs)
        row += 'L' if d < 0 else 'R'
    ra.append(row)
ra = outline(ra, 'LR', 'K')
svg('vanillara', 'Vanilla Conquer: Red Alert', ra,
    {'K': '#3a0000', 'R': '#a00000', 'L': '#ff4040'}, N)
