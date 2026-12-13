#!/usr/bin/env python3
"""Levels, pictures and texts: one source, used by both versions of the game.

    python3 tools/make_data.py            # writes gpbg_data.h (Flipper) and the data block in web/gpbg.js (browser)
    python3 tools/make_data.py --sheet    # also writes screenshots/sprites.png, every picture enlarged (needs Pillow)
    python3 tools/make_data.py --icon     # also writes gpbg.png, the 10x10 icon in the Flipper's app menu (needs Pillow)

tools/levels.json holds the 72 levels of the PC game (maps, par, critter routes, boss rounds and a solution of each
puzzle); tools/art.py holds the pictures and the texts.
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import art  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TICKS = 30                    # frames per second of the game
SETS = 8                      # boulder drop sets per boss round


def mirror(half):
    return [r + r[::-1] for r in half]


def pig_picture(rows, pig, big):
    """Fill in the coat of one guinea pig: the result only holds '.', 'X' and 'o'."""
    coat = dict(zip('rmh', pig['coat']))
    out = []
    for y, row in enumerate(rows):
        line = ''
        for x, ch in enumerate(row):
            if ch in coat:
                c = coat[ch]
                ch = 'X' if c == 1 or (c == 2 and (x + y) % 2 == 0) else 'o'
            elif ch == 'e':
                ch = 'o' if coat['h'] == 1 else 'X'
            line += ch
        out.append(line)
    if big:
        grid = [list(r) for r in out]
        for x, y, ch in pig['extra']:
            grid[y][x] = ch
        out = [''.join(r) for r in grid]
    elif pig['long']:
        feet = out[-1]
        out[-1] = ''.join('X' if (i + (0 if feet[1] == 'X' else 1)) % 2 == 0 else '.' for i in range(len(feet)))
    return out


def all_sprites():
    """(name, rows) in the order of the SP_ numbers."""
    s = []
    for size, pics in (('L_', art.L), ('S_', art.S)):
        for name in art.BOARD_ORDER:   # (the two pig pictures here are Yzma's; the game uses the ones per guinea pig below)
            s.append((size + name, pig_picture(pics[name], art.PIGS[0], False) if name.startswith('pig_') else pics[name]))
    for name, rows in art.MISC.items():
        s.append((name, rows))
    for pig in art.PIGS:
        n = pig['name'].lower()
        s.append((n + '_la', pig_picture(art.L['pig_a'], pig, False)))
        s.append((n + '_lb', pig_picture(art.L['pig_b'], pig, False)))
        s.append((n + '_sa', pig_picture(art.S['pig_a'], pig, False)))
        s.append((n + '_sb', pig_picture(art.S['pig_b'], pig, False)))
    for pig in art.PIGS:
        s.append((pig['name'].lower() + '_big', pig_picture(art.PIG_BIG, pig, True)))
    for name in art.BOSS_ORDER:
        s.append(('boss_' + name, mirror(art.BOSS_HALF[name])))
    for name, rows in s:
        w = len(rows[0])
        assert all(len(r) == w for r in rows), name
        assert set(''.join(rows)) <= set('.Xo'), name
    return s


def load_levels():
    with open(os.path.join(ROOT, 'tools', 'levels.json'), encoding='utf-8') as f:
        src = json.load(f)['levels']
    assert len(src) == 72
    maps, levels, patrols, bosses, drops = '', [], [], [], []
    for lv in src:
        w = max(len(r) for r in lv['map'])
        h = len(lv['map'])
        rows = [r.ljust(w) for r in lv['map']]
        assert set(''.join(rows)) <= set('# .PBGcvrRwKT'), lv['id']
        boss = 255
        if 'boss' in lv:
            b = lv['boss']
            ncat = len(b['catapults']) // 2
            entry = {'ncat': ncat, 'captive': {'': 0, 'Zoef': 1, 'Pepper': 2}[b['captive']], 'cat': b['catapults'],
                     'trig': b['trigger'], 'drops': [], 'moves': []}
            assert len(b['phases']) == 3
            for ph in b['phases']:
                sets = [ph['drops']] + [ph['alts'][i:i + ncat * 2] for i in range(0, len(ph['alts']), ncat * 2)]
                moves = [ph['moves']] + ph['altMoves']
                assert len(sets) == SETS and len(moves) == SETS and all(len(x) == ncat * 2 for x in sets)
                entry['drops'].append(len(drops))
                entry['moves'].append(moves)
                for st in sets:
                    drops.extend(st)
            boss = len(bosses)
            bosses.append(entry)
        first = len(patrols)
        for p in lv['patrols']:
            n = len(p['cells']) // 2
            assert 2 <= n <= 5
            patrols.append({'n': n, 'loop': 1 if p['loop'] else 0, 'period': round(p['period'] * TICKS), 'xy': p['cells']})
        assert lv['par_moves'] < 256 and lv['par_time'] < 256
        levels.append({'w': w, 'h': h, 'par': 0 if boss != 255 else lv['par_moves'], 'time': lv['par_time'],
                       'npat': len(lv['patrols']), 'pat': first, 'boss': boss, 'map': len(maps)})
        maps += ''.join(rows)
    return levels, maps, patrols, bosses, drops


def font_table():
    out = []
    for c in range(32, 92):
        g = art.FONT.get(chr(c))
        v = 0
        if g:
            for k in range(15):
                if g[k] == 'X':
                    v |= 1 << k
        out.append(v)
    return out


def c_str(s):
    return '"' + s.replace('\\', '\\\\').replace('"', '\\"') + '"'


def write_c(sprites, levels, maps, patrols, bosses, drops):
    o = ['/* Levels, pictures and texts of Guinea Pig Boulder Garden. Made by tools/make_data.py: do not edit by hand. */',
         '#pragma once', '#include <stdint.h>', '',
         '#define LEVEL_COUNT %d' % len(levels), '#define WORLD_COUNT 6', '#define PER_WORLD 12', '#define PIG_COUNT 5',
         '#define DROP_SETS %d' % SETS, '']
    o.append('/* every picture: where its pixels start in spr_px, and its size */')
    o.append('typedef struct {\n    uint16_t ofs;\n    uint8_t w, h;\n} Spr;')
    names, table, px = [], [], ''
    for name, rows in sprites:
        names.append('SP_' + name.upper())
        table.append('{%d, %d, %d}' % (len(px), len(rows[0]), len(rows)))
        px += ''.join(rows)
    o.append('enum {\n    ' + ',\n    '.join(names) + ',\n    SP_COUNT\n};')
    o.append('#define SP_SMALL (SP_S_BOULDER - SP_L_BOULDER) /* add to a board picture for its 6x6 version */')
    o.append('#define SP_PIG SP_YZMA_LA /* + pig * 4: big step a, big step b, small step a, small step b */')
    o.append('#define SP_PIGBIG SP_YZMA_BIG /* + pig */')
    o.append('#define SP_BOSS SP_BOSS_MOLE /* + world */')
    o.append('static const Spr sprs[SP_COUNT] = {')
    for i in range(0, len(table), 6):
        o.append('    ' + ', '.join(table[i:i + 6]) + ',')
    o.append('};')
    o.append("/* '.' nothing, 'X' dark, 'o' lit */")
    o.append('static const char spr_px[] =')
    for i in range(0, len(px), 96):
        o.append('    "' + px[i:i + 96] + '"')
    o[-1] += ';'
    o.append('')
    o.append("/* 3x5 font, space to Z, then '[' = the E with two dots: bit k is pixel k, counted row by row */")
    ft = font_table()
    o.append('static const uint16_t font[%d] = {' % len(ft))
    for i in range(0, len(ft), 10):
        o.append('    ' + ', '.join('0x%04x' % v for v in ft[i:i + 10]) + ',')
    o.append('};')
    o.append('')
    o.append('/* a level: size, par (moves; 0 for a boss), seconds for three stars, its critters, its boss (255 = none), its map */')
    o.append('typedef struct {\n    uint8_t w, h, par, par_time, npat, pat, boss;\n    uint16_t map;\n} LevelDef;')
    o.append('static const LevelDef level_defs[LEVEL_COUNT] = {')
    for i in range(0, len(levels), 4):
        o.append('    ' + ', '.join('{%d, %d, %d, %d, %d, %d, %d, %d}' % (v['w'], v['h'], v['par'], v['time'], v['npat'], v['pat'],
                                                                           v['boss'], v['map']) for v in levels[i:i + 4]) + ',')
    o.append('};')
    o.append("/* '#' wall, ' ' outside, '.' floor, P guinea pig, B boulder, G goal, c carrot, v lettuce, r pepper, w water,")
    o.append("   R treasure, K catapult, T the button */")
    o.append('static const char level_maps[] =')
    for i in range(0, len(maps), 96):
        o.append('    "' + maps[i:i + 96] + '"')
    o[-1] += ';'
    o.append('')
    o.append('/* a critter: number of cells of its route, round and round (1) or back and forth (0), frames per cell, the cells */')
    o.append('typedef struct {\n    uint8_t n, loop, period;\n    uint8_t xy[10];\n} PatrolDef;')
    o.append('static const PatrolDef patrol_defs[%d] = {' % len(patrols))
    for p in patrols:
        xy = p['xy'] + [0] * (10 - len(p['xy']))
        o.append('    {%d, %d, %d, {%s}},' % (p['n'], p['loop'], p['period'], ', '.join(str(v) for v in xy)))
    o.append('};')
    o.append('')
    o.append('/* a boss fight: catapults, who is in the cage (1 Zoef, 2 Pepper), the button, and per round where its')
    o.append('   %d drop sets start in boss_drops and the shortest solution of each */' % SETS)
    o.append('typedef struct {\n    uint8_t ncat, captive;\n    uint8_t cat[6];\n    uint8_t trig[2];\n    uint16_t drops[3];\n'
             '    uint8_t moves[3][DROP_SETS];\n} BossDef;')
    o.append('static const BossDef boss_defs[WORLD_COUNT] = {')
    for b in bosses:
        cat = b['cat'] + [0] * (6 - len(b['cat']))
        o.append('    {%d, %d, {%s}, {%d, %d}, {%s}, {%s}},' % (
            b['ncat'], b['captive'], ', '.join(map(str, cat)), b['trig'][0], b['trig'][1], ', '.join(map(str, b['drops'])),
            ', '.join('{' + ', '.join(map(str, m)) + '}' for m in b['moves'])))
    o.append('};')
    o.append('static const uint8_t boss_drops[%d] = {' % len(drops))
    for i in range(0, len(drops), 32):
        o.append('    ' + ', '.join(map(str, drops[i:i + 32])) + ',')
    o.append('};')
    o.append('')

    def strings(name, items, comment):
        o.append('/* %s */' % comment)
        o.append('static const char* const %s[%d] = {' % (name, len(items)))
        for s in items:
            o.append('    ' + c_str(s) + ',')
        o.append('};')

    strings('world_names', art.WORLDS, 'the worlds')
    strings('world_lines', art.TAGLINES, 'one line about each world')
    strings('boss_names', art.BOSSES, 'the boss of each world')
    strings('treasure_names', art.TREASURES, 'the treasure of each world (four of each)')
    strings('critter_names', art.CRITTER_NAMES, 'the critter of each world')
    strings('critter_tips', art.CRITTER_TIPS, 'what is special about it')
    strings('pig_names', [p['name'] for p in art.PIGS], 'the guinea pigs')
    strings('pig_about', [p['about'] for p in art.PIGS], 'who they are')
    strings('pig_skill', [p['skill'] for p in art.PIGS], 'their skill')
    strings('pig_skilltext', [p['skilltext'] for p in art.PIGS], 'and what it does')
    strings('pig_lines', [ln for p in art.PIGS for ln in p['lines']], 'four lines per guinea pig for the level card')
    o.append('static const uint8_t world_critter[WORLD_COUNT] = {%s}; /* its picture: SP_L_FROG + this */' % ', '.join(
        str(art.BOARD_ORDER.index(c) - art.BOARD_ORDER.index('frog')) for c in art.CRITTERS))
    with open(os.path.join(ROOT, 'gpbg_data.h'), 'w', encoding='utf-8') as f:
        f.write('\n'.join(o) + '\n')
    print('wrote gpbg_data.h: %d pictures (%d pixels), %d map cells, %d critters' % (len(sprites), len(px), len(maps), len(patrols)))


def write_js(sprites, levels, maps, patrols, bosses, drops):
    px, table, ids = '', [], {}
    for i, (name, rows) in enumerate(sprites):
        ids[name.upper()] = i
        table.append([len(px), len(rows[0]), len(rows)])
        px += ''.join(rows)
    data = {
        'SP': ids, 'sprs': table, 'px': px, 'font': font_table(),
        'levels': [[v['w'], v['h'], v['par'], v['time'], v['npat'], v['pat'], v['boss'], v['map']] for v in levels],
        'maps': maps,
        'patrols': [[p['n'], p['loop'], p['period'], p['xy']] for p in patrols],
        'bosses': [[b['ncat'], b['captive'], b['cat'], b['trig'], b['drops'], b['moves']] for b in bosses],
        'drops': drops,
        'worlds': art.WORLDS, 'lines': art.TAGLINES, 'bossNames': art.BOSSES, 'treasures': art.TREASURES,
        'critterNames': art.CRITTER_NAMES, 'critterTips': art.CRITTER_TIPS,
        'critter': [art.BOARD_ORDER.index(c) - art.BOARD_ORDER.index('frog') for c in art.CRITTERS],
        'pigs': [[p['name'], p['about'], p['skill'], p['skilltext'], p['lines']] for p in art.PIGS],
    }
    js = 'const D=' + json.dumps(data, separators=(',', ':')) + ';'
    path = os.path.join(ROOT, 'web', 'gpbg.js')
    if not os.path.exists(path):
        print('web/gpbg.js is not there yet: its data block was not written')
        return
    with open(path, encoding='utf-8') as f:
        src = f.read()
    a, b = src.index('/*DATA-BEGIN*/'), src.index('/*DATA-END*/')
    with open(path, 'w', encoding='utf-8') as f:
        f.write(src[:a] + '/*DATA-BEGIN*/\n' + js + '\n' + src[b:])
    print('wrote the data block in web/gpbg.js (%d bytes)' % len(js))


def sheet(sprites):
    from PIL import Image, ImageDraw
    z, pad = 5, 6
    x, y, rowh, placed = pad, pad, 0, []
    width = 900
    for name, rows in sprites:
        w, h = len(rows[0]) * z, len(rows) * z
        if x + w + pad > width:
            x, y, rowh = pad, y + rowh + pad + 10, 0
        placed.append((name, rows, x, y))
        x += w + pad
        rowh = max(rowh, h)
    im = Image.new('RGB', (width, y + rowh + pad + 10), (255, 138, 0))
    d = ImageDraw.Draw(im)
    for name, rows, x0, y0 in placed:
        d.rectangle([x0 - 1, y0 - 1, x0 + len(rows[0]) * z, y0 + len(rows) * z], outline=(230, 110, 0))
        for j, row in enumerate(rows):
            for i, ch in enumerate(row):
                if ch == 'X':
                    d.rectangle([x0 + i * z, y0 + j * z, x0 + i * z + z - 1, y0 + j * z + z - 1], fill=(28, 18, 8))
                elif ch == 'o':
                    d.rectangle([x0 + i * z, y0 + j * z, x0 + i * z + z - 1, y0 + j * z + z - 1], fill=(255, 190, 110))
    os.makedirs(os.path.join(ROOT, 'screenshots'), exist_ok=True)
    im.save(os.path.join(ROOT, 'screenshots', 'sprites.png'))
    print('wrote screenshots/sprites.png')


ICON = ["..........", "......X...", ".XX..XXXX.", "X.XX.X.XXX", "XXXX.XXXXX", "XXXX.XXXXX", ".XX..XXXX.", ".....X..X.",
        "..........", ".........."]


def icon():
    from PIL import Image
    im = Image.new('1', (10, 10), 0)
    for y, r in enumerate(ICON):
        for x, c in enumerate(r):
            if c == 'X':
                im.putpixel((x, y), 1)
    im.save(os.path.join(ROOT, 'gpbg.png'))
    print('wrote gpbg.png')


if __name__ == '__main__':
    sp = all_sprites()
    lv = load_levels()
    write_c(sp, *lv)
    write_js(sp, *lv)
    if '--sheet' in sys.argv:
        sheet(sp)
    if '--icon' in sys.argv:
        icon()
