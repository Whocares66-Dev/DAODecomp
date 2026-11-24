"""Which units were compiled /GL: the exe's link-time-code-generation evidence, mapped onto our source units.

Input: build/link/conventions.json (tools/link/conventions.py: each function's entry registers, which scratch
registers it may change, whether it returns, and where it reads ecx/edx after a direct call without rewriting it),
the facts store, the address library, our annotations, and the plain object set's per-file results.

Evidence of /GL (VC8 compiling one file gives every function a standard convention and assumes every call clobbers
eax, ecx and edx, so each of these needs link-time code generation, with both ends of the call in it):
  custom-callee     F takes an input in eax, ebx, esi or edi, or in edx without ecx
  calls-custom      F calls a custom-callee (it has to load that register)
  relies-on         F reads ecx/edx after a direct call to G without rewriting it, and G never changes that register
                    (G returns; G is not a hand-written CRT helper, whose conventions VC8 knows per file)
  relied-on         G above
Validation: a function with this evidence can't be matched by a per-file compile; any per-file MATCH among them is
listed as a contradiction (a misread by the scan, or a fold).

Claims (dev/to-addr-lib-*-ltcg*.tsv) are verified against the same evidence: verified-callee, verified-caller
(calls a custom callee or relies on a callee), relied-on (a callee others rely on), or standard (the claim misread a
thiscall/fastcall function, a fold, ...).

usage: python tools/link/gl_evidence.py [--claims tsv ...] [--attempts build/attempts.jsonl] [--out ...]
"""
import argparse
import bisect
import csv
import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import daodb  # noqa: E402

FUNC_RE = re.compile(r'//\s*FUNCTION:\s*(0x[0-9A-Fa-f]+)')
NORETURN = re.compile(r'_X(len|ran|invalid)|ThrowException|_invalid_parameter|abort|_exit\b|\bexit\b|_amsg_exit|'
                      r'terminate|_purecall')


def annotations():
    """address -> src unit (relative path) for every annotated function."""
    out = {}
    for p in daodb.src_files('.cpp'):
        try:
            t = p.read_text(encoding='utf-8', errors='replace')
        except OSError:
            continue
        rel = p.relative_to(ROOT).as_posix()
        for m in FUNC_RE.finditer(t):
            out.setdefault(int(m.group(1), 16), rel)
    return out


def per_file_results():
    """address -> 'match' | 'name' | 'bytes' from the plain object set's checker results."""
    p = ROOT / 'build' / 'link' / 'plain' / 'manifest.json'
    out = {}
    if not p.exists():
        return out
    for src, r in json.loads(p.read_text(encoding='utf-8')).items():
        for x in r.get('results') or []:
            try:
                ad = int(x['address'], 16)
            except (KeyError, ValueError):
                continue
            out[ad] = 'match' if x.get('match') else ('name' if x.get('byte_diffs') == 0 and
                                                      x.get('size') == x.get('original_size') else 'bytes')
    return out


def bucket(sub):
    sub = sub or 'unknown'
    return sub if sub.startswith(('ThirdParty', 'Compiler', 'Linker')) else 'engine'


def callees(addr):
    f = daodb.facts(addr) or {}
    out = []
    for c in f.get('callees') or []:
        try:
            out.append(int(c.get('address') or '', 16))
        except ValueError:  # an import (KERNEL32.DLL::...)
            pass
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--conventions', default=str(ROOT / 'build' / 'link' / 'conventions.json'))
    ap.add_argument('--claims', nargs='*', default=[])
    ap.add_argument('--attempts', help='build/attempts.jsonl: classify the give-ups whose notes say LTCG')
    ap.add_argument('--out', default=str(ROOT / 'build' / 'link' / 'gl-evidence.json'))
    a = ap.parse_args()
    conv = {int(r['address'], 16): r for r in json.loads(Path(a.conventions).read_text(encoding='utf-8'))}
    starts = sorted(conv)

    def owner(x):
        if x in conv:
            return x
        i = bisect.bisect_right(starts, x) - 1
        if i >= 0 and x < starts[i] + conv[starts[i]]['size']:
            return starts[i]
        return None

    custom = {ad for ad, r in conv.items() if r['class'] == 'custom'}
    why = defaultdict(set)
    edges = []
    for ad in custom:
        why[ad].add('custom-callee')
        for c in conv[ad]['callers']:
            o = owner(int(c, 16))
            if o is not None:
                why[o].add('calls-custom')
                edges.append(('calls-custom', o, ad))
    for ad, r in conv.items():
        for k in r['after']:
            reg, callee = k.split('@')
            g = conv.get(int(callee, 16))
            if g is None or g['class'] in ('asm', 'funclet') or not g.get('returns', True) or \
                    NORETURN.search(g.get('libname') or g.get('name') or '') or reg in g['clobbers']:
                continue
            why[ad].add('relies-on')
            why[int(callee, 16)].add('relied-on')
            edges.append(('relies-on-' + reg, ad, int(callee, 16)))
    ann = annotations()
    pf = per_file_results()
    rows = []
    for ad, w in sorted(why.items()):
        r = conv.get(ad, {})
        rows.append(dict(address='0x%08X' % ad, name=r.get('libname') or r.get('name'), subsystem=r.get('subsystem'),
                         bucket=bucket(r.get('subsystem')), why=sorted(w), live=r.get('live'), unit=ann.get(ad),
                         per_file=pf.get(ad)))
    # a function with evidence that a per-file compile matches: only 'relied-on' alone is compatible (the callee's own
    # code is unchanged; only its callers know it keeps a register)
    contra = [x for x in rows if x['per_file'] == 'match' and set(x['why']) - {'relied-on'}]
    out = dict(functions=len(rows),
               by_bucket=dict(Counter(x['bucket'] for x in rows).most_common()),
               by_reason=dict(Counter(w for x in rows for w in x['why']).most_common()),
               annotated=sum(1 for x in rows if x['unit']),
               per_file=dict(Counter(x['per_file'] or 'not annotated' for x in rows).most_common()),
               contradictions=len(contra), contradiction_rows=contra[:200],
               units=sorted({x['unit'] for x in rows if x['unit']}), rows=rows,
               edges=[(k, '0x%08X' % x, '0x%08X' % y) for k, x, y in edges])
    out['engine_by_subsystem'] = dict(Counter(x['subsystem'] for x in rows if x['bucket'] == 'engine').most_common())

    claims = []
    for path in a.claims:
        with open(path, encoding='utf-8') as f:
            for r in csv.DictReader(f, delimiter='\t'):
                try:
                    ad = int(r['address'], 16)
                except (KeyError, ValueError, TypeError):
                    continue
                o = owner(ad)
                c = conv.get(o) if o is not None else None
                w = why.get(o, set()) if o is not None else set()
                if c is None:
                    verdict = 'no-facts'
                elif 'custom-callee' in w:
                    verdict = 'verified-callee'
                elif w & {'calls-custom', 'relies-on'}:
                    verdict = 'verified-caller'
                elif 'relied-on' in w:
                    verdict = 'relied-on'
                elif c['class'] in ('asm', 'funclet'):
                    verdict = c['class']
                else:
                    verdict = 'standard (%s)' % ('+'.join(c['live']) or 'no register inputs')
                claims.append(dict(address='0x%08X' % ad, file=Path(path).name, verdict=verdict,
                                   bucket=bucket(c and c.get('subsystem')), subsystem=c and c.get('subsystem'),
                                   name=c and (c.get('libname') or c.get('name')), unit=ann.get(o),
                                   per_file=pf.get(o), claim=(r.get('agent_saw') or '')[:200]))
    out['claims'] = claims
    out['claims_by_verdict'] = dict(Counter(x['verdict'].split(' ')[0] for x in claims).most_common())
    out['claims_verified_by_bucket'] = dict(Counter(x['bucket'] for x in claims
                                                    if x['verdict'].startswith('verified')).most_common())

    if a.attempts:
        recs = {}
        for ln in open(a.attempts, encoding='utf-8'):
            try:
                r = json.loads(ln)
            except ValueError:
                continue
            if r.get('address') and 'LTCG' in (r.get('notes') or '')[:300]:
                recs[r['address']] = r
        att = Counter()
        att_rows = []
        for addr, r in recs.items():
            try:
                ad = int(addr, 16)
            except ValueError:
                continue
            o = owner(ad)
            w = why.get(o, set()) if o is not None else set()
            # its own code shows LTCG, or a callee it calls is custom / relied on (its callers' code differs)
            if w & {'custom-callee', 'calls-custom', 'relies-on'}:
                v = 'ltcg-evidence'
            elif o is not None and any(c in custom for c in callees(o)):
                v = 'ltcg-evidence'
            elif o is None:
                v = 'no-facts'
            else:
                v = 'no-ltcg-evidence'
            now = pf.get(ad)
            att[(v, r.get('result'), now or 'not in src')] += 1
            att_rows.append(dict(address=addr, verdict=v, result=r.get('result'), per_file_now=now,
                                 bucket=bucket(daodb.subsystem(ad)), note=(r.get('notes') or '')[:160]))
        out['attempts'] = dict(total=len(att_rows), by=dict((' / '.join(k), n) for k, n in att.most_common()),
                               by_verdict=dict(Counter(x['verdict'] for x in att_rows).most_common()),
                               evidence_by_bucket=dict(Counter(x['bucket'] for x in att_rows
                                                               if x['verdict'] == 'ltcg-evidence').most_common()))
        out['attempt_rows'] = att_rows
    Path(a.out).write_text(json.dumps(out, indent=0), encoding='utf-8')
    print(json.dumps({k: v for k, v in out.items() if k not in ('rows', 'claims', 'units', 'edges', 'attempt_rows',
                                                                 'contradiction_rows')}, indent=1))


if __name__ == '__main__':
    main()
