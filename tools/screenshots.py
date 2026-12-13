#!/usr/bin/env python3
"""The pictures in screenshots/, made by playing the browser version from a script (needs Node.js and Pillow).

    python3 tools/screenshots.py
"""
import os
import subprocess
import tempfile

from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DARK, LIT, EDGE = (28, 18, 8), (255, 138, 0), (58, 59, 63)

SCRIPT = """seed 5
f 112
dump title
seed 5
play 3
k rrdd
k dllllll
f 2
dump level
seed 31
pig 1
play 30
f 44
k dd
dump critters
seed 78
play 47
wait
k l
f 70
dump boss
seed 3
""" + ''.join('clear %d %d\n' % (i, 3 if i % 3 else 2) for i in range(17)) + """f 100
k o
k do
dump levels
k b
k do
k r
dump pig
start 12
f 10
dump world
seed 9
pig 2
start 23
k o
f 20
dump bosscard
"""


def picture(tmp, name):
    im = Image.open(os.path.join(tmp, name + '.pbm')).convert('1')
    out = Image.new('RGB', im.size, LIT)
    src, dst = im.load(), out.load()
    for y in range(im.size[1]):
        for x in range(im.size[0]):
            if src[x, y] == 0:
                dst[x, y] = DARK
    return out


def grid(tmp, names, cols, zoom, path):
    gap = 4 * zoom // 3
    rows = (len(names) + cols - 1) // cols
    sheet = Image.new('RGB', (cols * 128 * zoom + (cols + 1) * gap, rows * 64 * zoom + (rows + 1) * gap), EDGE)
    for i, name in enumerate(names):
        im = picture(tmp, name).resize((128 * zoom, 64 * zoom), Image.NEAREST)
        sheet.paste(im, (gap + (i % cols) * (128 * zoom + gap), gap + (i // cols) * (64 * zoom + gap)))
    sheet.save(os.path.join(ROOT, 'screenshots', path))
    print('wrote screenshots/' + path)


if __name__ == '__main__':
    tmp = tempfile.mkdtemp(prefix='gpbg-shots-')
    subprocess.run(['node', os.path.join(ROOT, 'test', 'player.js')], input=SCRIPT, text=True, check=True, env=dict(os.environ, OUT=tmp))
    grid(tmp, ['title', 'level', 'critters', 'boss'], 2, 3, 'boulder-garden.png')
    grid(tmp, ['levels', 'pig', 'world', 'bosscard'], 2, 3, 'screens.png')
    for name in ('title', 'level', 'boss'):   # single screens, 128x64, for pictures of the game on a Flipper
        picture(tmp, name).save(os.path.join(ROOT, 'screenshots', 'screen-%s.png' % name))
