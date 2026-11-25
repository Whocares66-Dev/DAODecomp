"""Class definitions and their spans in header text, for the header comparison tools (header_gen, header_measure,
header_compare): the opening pattern also accepts DLL annotations and out-of-class definitions of nested types."""
import re

import classdb

HEADER_OPEN = re.compile(r'\b(namespace|class|struct|union)\s+(?:__declspec\s*\(\w+(?:\([^()]*\))?\)\s*)*'
                         r'([A-Za-z_]\w*(?:::[A-Za-z_]\w*)*)\s*(?::(?!:)[^{;()]*)?\{')


def class_spans(text, openings=HEADER_OPEN):
    """Qualified definitions and their exact spans in the supplied source."""
    code = classdb.strip(text)
    stack = []
    opens = {m.end() - 1: m for m in openings.finditer(code)}
    for i, ch in enumerate(code):
        if ch == '{':
            m = opens.get(i)
            if m:
                stack.append((m.group(1), m.group(2), m.start()))
            else:
                stack.append((None, None, i))
        elif ch == '}' and stack:
            kind, name, start = stack.pop()
            if kind in ('class', 'struct', 'union'):
                scope = [n for k, n, _ in stack if k in ('namespace', 'class', 'struct')]
                end = code.find(';', i)
                yield '::'.join(scope + [name]), start, end + 1 if 0 <= end - i < 3 else i + 1


# a pad: an unproven extent kept as a byte array (pad*, pNN, unk*): the generator splits these, the strict check
# exempts them; one definition for both
PADRE = re.compile(r'^([ \t]*)((?:unsigned[ \t]+)?char)[ \t]+((?:pad|p[0-9A-Fa-f]{2,4}|unk)\w*)[ \t]*\[([^\]\n]+)\][ \t]*;[ \t]*$', re.M)
