#!/usr/bin/env python3
"""Tests of both versions of the game. Needs gcc and Node.js.

    python3 test/run.py

1. Builds the Flipper version (gpbg.c) for the PC against the stand-in for the Flipper API in this folder, with
   the warning flags of the Flipper app build and with address and undefined-behaviour checks on.
2. Walks the stored solution of all 66 puzzles in both versions: every step must be possible, every push must
   happen where the solution says so, and the level must be complete at the end.
3. Plays all six boss fights to the end in both versions (the test puts the boulders on the catapults).
4. Plays scripts of menus, levels and random keys in both versions and compares them: the state of the game and
   a checksum of the picture must be the same, line for line.
5. Runs the app's own main loop with random keys.
"""
import json
import os
import random
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CFLAGS = ['-std=gnu2x', '-O1', '-g', '-Wall', '-Wextra', '-Werror', '-Wredundant-decls', '-Wdouble-promotion',
          '-Wno-unused-function', '-fsanitize=address,undefined', '-fno-sanitize-recover=all']
failed = 0


def check(name, ok, detail=''):
    global failed
    print(('ok    ' if ok else 'FAIL  ') + name + (' ' + detail if detail else ''))
    if not ok:
        failed += 1


def run_c(exe, script, env=None):
    r = subprocess.run([exe], input=script, capture_output=True, text=True, env=dict(os.environ, **(env or {})))
    if r.returncode != 0:
        print(r.stderr[-2000:])
    return r.returncode, r.stdout


def run_js(script):
    r = subprocess.run(['node', os.path.join(ROOT, 'test', 'player.js')], input=script, capture_output=True, text=True)
    if r.returncode != 0:
        print(r.stderr[-2000:])
    return r.returncode, r.stdout


def both(exe, name, script):
    """The same script in both versions: the output must be the same. Gives the lines."""
    rc, c = run_c(exe, script)
    rj, j = run_js(script)
    same = rc == 0 and rj == 0 and c == j
    detail = '(%d lines)' % len(c.splitlines())
    if rc == 0 and rj == 0 and c != j:
        for n, (a, b) in enumerate(zip(c.splitlines(), j.splitlines())):
            if a != b:
                detail = 'first difference at line %d:\n  C  %s\n  JS %s' % (n + 1, a, b)
                break
    check(name, same, detail)
    return c.splitlines()


def mash(rng, frames):
    """Random keys for about this many frames, with the state and a checksum every few commands."""
    out, n = [], 0
    while n < frames:
        r = rng.random()
        if r < .55:
            keys = ''.join(rng.choice('udlrudlrudlro') for _ in range(rng.randint(1, 6)))
            out.append('k ' + keys)
            n += 4 * len(keys)
        elif r < .75:
            k = rng.randint(2, 25)
            out.append('hold %s %d' % (rng.choice('udlr'), k))
            n += k
        elif r < .8:
            out.append('k b')
            out.append('k ' + rng.choice(['o', 'b', 'do', 'ddo', 'dddo', 'b']))
            n += 12
        else:
            k = rng.randint(1, 40)
            out.append('f %d' % k)
            n += k
        if rng.random() < .3:
            out += ['state', 'hash']
    return out + ['state', 'hash']


def main():
    with open(os.path.join(ROOT, 'tools', 'levels.json'), encoding='utf-8') as f:
        levels = json.load(f)['levels']
    tmp = tempfile.mkdtemp(prefix='gpbg-test-')
    exe = os.path.join(tmp, 'player')
    r = subprocess.run(['gcc'] + CFLAGS + ['-I' + os.path.join(ROOT, 'test', 'include'), '-I' + ROOT,
                                           os.path.join(ROOT, 'test', 'player.c'), os.path.join(ROOT, 'test', 'fzsim.c'),
                                           os.path.join(ROOT, 'test', 'messages.c'), '-o', exe], capture_output=True, text=True)
    check('gpbg.c builds without warnings', r.returncode == 0, r.stderr[-3000:])
    if r.returncode != 0:
        return 1
    os.environ['FZSIM_DATA'] = tmp
    os.environ['OUT'] = tmp

    # the stored solutions
    demos = [lv for lv in levels if 'demo' in lv]
    script = 'seed 7\n' + ''.join('play %d\nnocrit\ndemo %s\n' % (lv['id'] - 1, lv['demo']) for lv in demos)
    lines = both(exe, 'the solutions of %d puzzles walk the same in both versions' % len(demos), script)
    bad = [lv['id'] for lv, ln in zip(demos, lines)
           if not ln.startswith('demo bad=0 complete=1 moves=%d ' % len(lv['demo']))]
    check('every solution is possible and completes its level', len(lines) == len(demos) and not bad, 'not: %s' % bad if bad else '')

    # the boss fights, to the end
    for world in range(6):
        lv = world * 12 + 11
        b = levels[lv]['boss']
        tx, ty = b['trigger']
        script = ['seed %d' % (world + 1), 'debug', 'play %d' % lv, 'nocrit']
        for _ in range(3):
            script += ['wait', 'noslam', 'cats', 'tp %d %d' % (tx, ty - 1), 'k d', 'state', 'hash', 'f 30', 'hash']
        script += ['f 120', 'state', 'hash', 'k o', 'f 60', 'state', 'hash', 'k o', 'f 20', 'state', 'hash']
        lines = both(exe, 'boss fight of world %d' % (world + 1), '\n'.join(script) + '\n')
        won = [ln for ln in lines if ln.startswith('st=10 ')]
        check('  the boss goes down and the level is won', bool(won) and 'bhp=0' in won[0])

    # a walk through the menus, then random keys from many starting points
    script = ['seed 11', 'f 100', 'hash', 'k o', 'hash', 'k do', 'hash', 'k rdo', 'state', 'hash', 'f 80', 'k o', 'f 5', 'hash', 'k b', 'hash',
              'k do', 'k do', 'hash', 'k b', 'k ddo', 'k r', 'hash', 'k o', 'k dddo', 'hash', 'k rrr', 'hash', 'k o', 'k ddddo', 'hash',
              'k dddddo', 'f 400', 'hash', 'hold o 300', 'hash', 'f 900', 'state', 'hash',
              'seed 12', 'f 100', 'k uuddlrlr', 'state', 'hash', 'k o', 'k do', 'k rrrrrrr', 'hash', 'k dll', 'hash', 'k o', 'f 3', 'hash', 'state']
    both(exe, 'menus, level select, guinea pigs, help, credits, debug mode', '\n'.join(script) + '\n')
    rng = random.Random(2026)
    for n in range(24):
        lv = rng.choice([0, 3, 15, 16, 22, 30, 37, 43, 48, 52, 57, 60, 65, 68, 11, 23, 35, 47, 59, 71])
        script = ['seed %d' % rng.randint(1, 10 ** 9), 'debug', 'pig %d' % rng.randint(0, 4),
                  ('start %d' if rng.random() < .3 else 'play %d') % lv] + mash(rng, 1500)
        both(exe, 'random keys %2d, level %d-%02d' % (n + 1, lv // 12 + 1, lv % 12 + 1), '\n'.join(script) + '\n')

    # the app itself: start, save, random keys, quit
    # (Back on the title screen closes the app, so it is started again and again until the frames are used up;
    # every start reads the save the last one wrote)
    rc, out = run_c(exe, 'app\n' * 200, {'FZSIM_FRAMES': '30000', 'FZSIM_KEYS': '1'})
    runs = out.strip().splitlines()
    check("the app's own main loop: 30,000 frames of random keys", rc == 0 and len(runs) == 200 and all(r.startswith('app=0 ') for r in runs),
          runs[-1] if runs else '')
    print('\n%s' % ('everything passed' if not failed else '%d FAILED' % failed))
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
