#!/usr/bin/env python
"""Score function bodies of our sources against an outside reference tree.

usage: DAO_SDK_TREE=<dir> python tools/sdk_similarity.py [--mode both|strict|norm] [--threshold 0.5]
                                                         [--min-tokens 24] [--all] file.cpp ...

Method: comments, preprocessor lines and string/char literal contents are stripped; the rest is split into
tokens. A function body is scored by containment: the fraction of its 8-token shingles that occur anywhere in
the tree. "strict" uses identifiers as written; "norm" replaces every non-keyword identifier by one
placeholder (numbers and operators kept), so renamed locals and parameters do not hide a copy.

The tree location comes only from the environment variable DAO_SDK_TREE. Nothing about it is printed or
stored (the shingle cache lives in scratch/ under a hash of the file list and sizes).

Exit status 1 when any scored function (at least --min-tokens body tokens) has norm containment >= threshold.
Bodies shorter than --min-tokens are listed as "short": any implementation of them looks the same.
"""
import argparse
import hashlib
import os
import pickle
import re
import sys

N = 8
KEYWORDS = set("""alignas alignof and and_eq asm auto bitand bitor bool break case catch char class compl const
const_cast constexpr continue default delete do double dynamic_cast else enum explicit export extern false float
for friend goto if inline int long mutable namespace new noexcept not not_eq nullptr operator or or_eq private
protected public register reinterpret_cast return short signed sizeof static static_cast struct switch template
this throw true try typedef typeid typename union unsigned using virtual void volatile wchar_t while xor xor_eq
__int8 __int16 __int32 __int64 __forceinline __cdecl __stdcall __thiscall __fastcall __declspec""".split())

TOKEN_RE = re.compile(
    r"[A-Za-z_][A-Za-z0-9_]*|0[xX][0-9A-Fa-f]+[uUlL]*|[0-9]+\.?[0-9]*(?:[eE][+-]?[0-9]+)?[fFuUlL]*|\.[0-9]+[fF]?"
    r"|::|->|\+\+|--|<<=|>>=|<<|>>|<=|>=|==|!=|&&|\|\||\+=|-=|\*=|/=|%=|&=|\|=|\^=|\S")


def strip(text):
    out = []
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        if c == '/' and i + 1 < n and text[i + 1] == '/':
            while i < n and text[i] != '\n':
                i += 1
        elif c == '/' and i + 1 < n and text[i + 1] == '*':
            j = text.find('*/', i + 2)
            i = n if j < 0 else j + 2
            out.append(' ')
        elif c in '"\'':
            q = c
            i += 1
            while i < n and text[i] != q:
                if text[i] == '\\':
                    i += 1
                i += 1
            i += 1
            out.append(' "" ' if q == '"' else ' 0 ')
        else:
            out.append(c)
            i += 1
    text = ''.join(out)
    lines = []
    cont = False
    for ln in text.split('\n'):
        if cont or ln.lstrip().startswith('#'):
            cont = ln.rstrip().endswith('\\')
            continue
        lines.append(ln)
    return '\n'.join(lines)


def tokens(text):
    return TOKEN_RE.findall(strip(text))


def norm(toks):
    return ['I' if (t[0].isalpha() or t[0] == '_') and t not in KEYWORDS else t for t in toks]


def shingles(toks):
    return {hash(tuple(toks[i:i + N])) for i in range(len(toks) - N + 1)}


def tree_index(root):
    files = []
    for d, _, fs in os.walk(root):
        for f in fs:
            if f.lower().endswith(('.cpp', '.h', '.inl', '.c', '.hpp')):
                p = os.path.join(d, f)
                files.append((p, os.path.getsize(p)))
    files.sort()
    key = hashlib.sha1(repr([(os.path.relpath(p, root), s) for p, s in files]).encode()).hexdigest()[:16]
    here = os.path.dirname(os.path.abspath(__file__))
    cache = os.path.join(here, '..', 'scratch', 'sdk_sim_' + key + '.pkl')
    # python hash() of tuples of str is salted per process, so use a stable digest instead
    if os.path.exists(cache):
        with open(cache, 'rb') as fh:
            return pickle.load(fh)
    strict, nrm = set(), set()
    for p, _ in files:
        with open(p, 'r', errors='replace') as fh:
            t = tokens(fh.read())
        strict |= {stable(t[i:i + N]) for i in range(len(t) - N + 1)}
        t = norm(t)
        nrm |= {stable(t[i:i + N]) for i in range(len(t) - N + 1)}
    os.makedirs(os.path.dirname(cache), exist_ok=True)
    with open(cache, 'wb') as fh:
        pickle.dump((strict, nrm), fh)
    return strict, nrm


def stable(seq):
    return hashlib.blake2b(' '.join(seq).encode(), digest_size=8).digest()


CONTAINER = {'namespace', 'class', 'struct', 'union', 'enum', 'extern'}


def functions(toks):
    """Yield (name, body_tokens) for every function definition (recursing into namespaces and classes)."""
    res = []

    def match(i):
        d = 0
        while i < len(toks):
            if toks[i] == '{':
                d += 1
            elif toks[i] == '}':
                d -= 1
                if d == 0:
                    return i
            i += 1
        return len(toks) - 1

    def walk(lo, hi):
        i = lo
        start = lo
        while i < hi:
            t = toks[i]
            if t == ';':
                start = i + 1
            elif t == '{':
                end = match(i)
                head = toks[start:i]
                if head and head[0] in CONTAINER and '(' not in head[:3] and not (
                        head[0] == 'enum'):
                    walk(i + 1, end)
                elif head and head[0] == 'enum' or (head and head[0] == 'extern' and len(head) <= 2):
                    pass
                elif '(' in head:
                    name = ''
                    for k, h in enumerate(head):
                        if h == '(':
                            j = k - 1
                            if j >= 0 and head[j] == 'operator':
                                name = 'operator'
                            elif j >= 0 and not (head[j][0].isalpha() or head[j][0] == '_'):
                                m = j
                                while m > 0 and head[m - 1] != 'operator':
                                    m -= 1
                                name = ''.join(head[m - 1:k]) if m > 0 else head[j]
                            else:
                                name = head[j]
                                q = j
                                while q >= 2 and head[q - 1] == '::':
                                    name = head[q - 2] + '::' + name
                                    q -= 2
                            break
                    res.append((name, toks[i + 1:end]))
                i = end
                start = i + 1
            i += 1

    walk(0, len(toks))
    return res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('files', nargs='+')
    ap.add_argument('--threshold', type=float, default=0.5)
    ap.add_argument('--min-tokens', type=int, default=24)
    ap.add_argument('--mode', default='both')
    ap.add_argument('--by', default='norm', choices=['norm', 'strict'], help='which score the threshold applies to')
    ap.add_argument('--all', action='store_true', help='list every function, not only the flagged ones')
    a = ap.parse_args()
    root = os.environ.get('DAO_SDK_TREE')
    if not root or not os.path.isdir(root):
        sys.exit('set DAO_SDK_TREE to the reference tree directory')
    strict, nrm = tree_index(root)
    bad = 0
    for f in a.files:
        with open(f, 'r', errors='replace') as fh:
            toks = tokens(fh.read())
        fns = functions(toks)
        tot = flagged = short = 0
        worst = 0.0
        for name, body in fns:
            nb = len(body)
            if nb < N:
                short += 1
                continue
            ts = [stable(body[i:i + N]) for i in range(nb - N + 1)]
            sc = sum(1 for s in ts if s in strict) / len(ts)
            nb2 = norm(body)
            tn = [stable(nb2[i:i + N]) for i in range(nb - N + 1)]
            nc = sum(1 for s in tn if s in nrm) / len(tn)
            tot += 1
            isshort = nb < a.min_tokens
            key = sc if a.by == 'strict' else nc
            if isshort:
                short += 1
            elif key >= a.threshold:
                flagged += 1
                bad += 1
            worst = max(worst, key if not isshort else 0)
            if a.all or (key >= a.threshold and not isshort):
                print('%s  %-6s strict=%.2f norm=%.2f tokens=%d %s' % (
                    os.path.basename(f), 'SHORT' if isshort else ('FLAG' if key >= a.threshold else 'ok'),
                    sc, nc, nb, name))
        print('%s: %d functions scored, %d short, %d flagged (norm >= %.2f), worst norm %.2f' % (
            os.path.basename(f), tot, short, flagged, a.threshold, worst))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
