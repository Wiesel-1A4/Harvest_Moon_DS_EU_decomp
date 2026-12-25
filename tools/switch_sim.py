"""Recover the case values of a compiled `switch` (compare trees + jump tables) from the dsd listing.

mwcc lowers big sparse switches into binary compare trees (`cmp; bgt; bge`, constants derived from a
literal: `sub r1, r2, #0x91`) with dense runs as jump tables (`addls pc, pc, rX, lsl #2`,
`subs; addpl pc`). This tool executes the tree for every value in a range and prints which label
each value reaches, grouped per case body in body-address order - the order in which the case
labels have to be written for mwcc to emit the bodies in the same order (see Batch V / BA idioms).

usage:
  python tools/switch_sim.py FUNC START VALREG LO HI BODY_LO BODY_HI [--default LABEL]
    FUNC       function address or name (listing from tools/func.py)
    START      label where the tree starts (`.L_02128684`, the instruction after it is executed
               first; a `bl ...PopInt` there is skipped) or `@N` = instruction index N of the listing
    VALREG     register holding the switch value at START (r0, r1, ...)
    LO HI      value range to simulate (e.g. -16 0x1000)
    BODY_LO/HI address range of the case bodies: reaching any label in it ends the walk
  --default LABEL   label of the default body (not printed)

example (event_state in ScriptRunner::CallNative):
  python tools/switch_sim.py 0x02128100 .L_02128684 r0 0 0x1000 0x02128eb4 0x0212975c --default .L_0212975c
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def s32(x):
    x &= 0xffffffff
    return x - (1 << 32) if x & 0x80000000 else x


def listing(func):
    if Path(func).is_file():  # a saved listing (e.g. `python tools/func.py ADDR --no-c > f.txt`)
        text = Path(func).read_text(errors='replace')
        return text.split('--- asm (dsd)', 1)[-1].splitlines()
    out = subprocess.run([sys.executable, str(ROOT / 'tools' / 'func.py'), func, '--no-c'],
                         capture_output=True, text=True).stdout
    if '--- asm (dsd)' in out:
        return out.split('--- asm (dsd)', 1)[1].splitlines()
    # renamed since build/asm was generated: find the function by its address comment
    addr = int(func, 16)
    pat = re.compile(r'^\S+: ; 0x%08x$' % addr)
    for f in sorted((ROOT / 'build' / 'asm').rglob('*.s')):
        lines = f.read_text(errors='replace').splitlines()
        for k, l in enumerate(lines):
            if pat.match(l.strip()):
                end = next(j for j in range(k, len(lines)) if 'func_end' in lines[j])
                return lines[k:end]
    sys.exit('no listing for %s' % func)


def parse(lines):
    insns, labels, words = [], {}, {}
    for l in lines:
        s = l.strip()
        if not s or s.startswith(';') or s.startswith('arm_func') or s.startswith('thumb_func'):
            continue
        m = re.match(r'^(\.L_[0-9a-f]+):\s*\.word\s+(\S+)', s)
        if m:
            v = m.group(2)
            words[m.group(1)] = int(v, 16) if v.startswith('0x') else v
            continue
        m = re.match(r'^(\.L_[0-9a-f]+):', s)
        if m:
            labels[m.group(1)] = len(insns)
            continue
        if re.match(r'^\w+:', s):  # function label
            continue
        insns.append(s.split(';')[0].strip())
    return insns, labels, words


BRANCHES = ('b', 'beq', 'bne', 'bgt', 'bge', 'blt', 'ble', 'bhi', 'bls', 'bhs', 'blo', 'bpl', 'bmi')


def run(insns, labels, words, start, valreg, v, stops):
    regs = {valreg: v & 0xffffffff}
    i = int(start[1:]) if start.startswith('@') else labels[start]
    at = {idx: name for name, idx in labels.items()}
    flags = None
    for _ in range(2000):
        if i in at and at[i] in stops:
            return at[i]
        s = insns[i]
        op, _, rest = s.partition(' ')
        args = [a.strip() for a in rest.split(',')] if rest else []

        def val(a):
            return int(a[1:], 0) & 0xffffffff if a.startswith('#') else regs[a]

        def cond_ok(c):
            a, b = flags
            sa, sb, ua, ub = s32(a), s32(b), a & 0xffffffff, b & 0xffffffff
            return {'gt': sa > sb, 'ge': sa >= sb, 'lt': sa < sb, 'le': sa <= sb, 'eq': ua == ub,
                    'ne': ua != ub, 'hi': ua > ub, 'ls': ua <= ub, 'hs': ua >= ub, 'lo': ua < ub,
                    'pl': s32(a - b) >= 0, 'mi': s32(a - b) < 0, '': True}[c]
        if op == 'bl' and 'Pop' in rest:
            i += 1
            continue
        if op == 'mov':
            regs[args[0]] = val(args[1])
        elif op == 'mvn':
            regs[args[0]] = ~val(args[1]) & 0xffffffff
        elif op == 'ldr' and args[1].startswith('.L_'):
            regs[args[0]] = words[args[1]]
        elif op in ('add', 'sub', 'rsb', 'subs'):
            a, b = val(args[1]), val(args[2])
            regs[args[0]] = {'add': a + b, 'sub': a - b, 'subs': a - b, 'rsb': b - a}[op] & 0xffffffff
            if op == 'subs':
                flags = (a, b)
        elif op == 'cmp':
            flags = (val(args[0]), val(args[1]))
        elif op.startswith('add') and args and args[0] == 'pc':
            if cond_ok(op[3:]):
                i = i + 2 + regs[args[2]]
                continue
        elif op in BRANCHES:
            if op == 'b' or cond_ok(op[1:]):
                i = labels[args[0]]
                continue
        else:
            return 'unhandled: ' + s
        i += 1
    return 'loop'


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('func')
    ap.add_argument('start')
    ap.add_argument('valreg')
    ap.add_argument('lo')
    ap.add_argument('hi')
    ap.add_argument('body_lo')
    ap.add_argument('body_hi')
    ap.add_argument('--default')
    a = ap.parse_args()
    insns, labels, words = parse(listing(a.func))
    blo, bhi = int(a.body_lo, 16), int(a.body_hi, 16)
    stops = {n for n in labels if blo <= int(n[3:], 16) <= bhi}
    groups = {}
    for v in range(int(a.lo, 0), int(a.hi, 0) + 1):
        r = run(insns, labels, words, a.start, a.valreg, v, stops)
        if r == a.default:
            continue
        groups.setdefault(r, []).append(v)
    for lab in sorted(groups, key=lambda x: int(x[3:], 16) if x.startswith('.L_') else 0):
        print(lab, ' '.join(hex(v) for v in groups[lab]))


if __name__ == '__main__':
    main()
