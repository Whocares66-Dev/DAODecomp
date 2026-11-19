#!/usr/bin/env python3
"""One decompilation agent as a direct Messages API loop: the light-weight alternative to a `claude -p` process per
agent. tools/drive.py runs many of these as threads in one process (--runner api); the CPU they need is the
compiler's, not an agent harness's.

usage (one function, for trying it): python tools/apiworker.py 0x004517F0 [--model claude-haiku-5-5]

The agent gets AGENTS.md and docs/compiler_tips.md as its system prompt (cached), the function's packet as its first
message, and these tools, all pinned to its own function:
  read_file(path)              any file in the repository except .env and the game files
  list_dir(path)               a directory's entries
  write_file(path, content)    only under scratch/<address>/
  edit_file(path, old, new)    only under scratch/<address>/, old must occur exactly once
  check(full)                  python tools/daocheck.py scratch/<address>/candidate.cpp [--full]
  finish(result, notes)        accept (MATCH) or give up, through tools/accept.py, with the harness's own check count
The harness enforces the check budget: past it, only finish is allowed.
"""
import argparse
import os
import subprocess
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import daodb  # noqa: E402

REPO = daodb.REPO
BELOW_NORMAL = getattr(subprocess, 'BELOW_NORMAL_PRIORITY_CLASS', 0)
MODELS = {'haiku': 'claude-haiku-5-5', 'sonnet': 'claude-sonnet-5-5', 'opus': 'claude-opus-5-5'}
# $ per million tokens: input, output, cache read, cache write (5-minute)
PRICES = {'claude-haiku-5-5': (0.10, 0.50, 0.01, 0.125), 'claude-sonnet-5-5': (2.0, 10.0, 0.10, 2.5),
          'claude-opus-5-5': (4.0, 20.0, 0.20, 5.0)}
LABELS = {'claude-haiku-5-5': 'Claude Haiku 5.5', 'claude-sonnet-5-5': 'Claude Sonnet 5.5', 'claude-opus-5-5': 'Claude Opus 5.5'}

TOOLS = [
    {'name': 'read_file', 'description': 'Read a text file of the repository (path relative to the repository root).',
     'input_schema': {'type': 'object', 'properties': {'path': {'type': 'string'}}, 'required': ['path'],
                      'additionalProperties': False}, 'strict': True},
    {'name': 'list_dir', 'description': 'List a directory of the repository (path relative to the root).',
     'input_schema': {'type': 'object', 'properties': {'path': {'type': 'string'}}, 'required': ['path'],
                      'additionalProperties': False}, 'strict': True},
    {'name': 'write_file', 'description': 'Write a whole file under scratch/<your address>/ (usually candidate.cpp).',
     'input_schema': {'type': 'object', 'properties': {'path': {'type': 'string'}, 'content': {'type': 'string'}},
                      'required': ['path', 'content'], 'additionalProperties': False}, 'strict': True},
    {'name': 'edit_file', 'description': 'Replace one exact occurrence of old_text with new_text in a file under scratch/<your address>/.',
     'input_schema': {'type': 'object', 'properties': {'path': {'type': 'string'}, 'old_text': {'type': 'string'},
                                                       'new_text': {'type': 'string'}},
                      'required': ['path', 'old_text', 'new_text'], 'additionalProperties': False}, 'strict': True},
    {'name': 'check', 'description': 'Compile scratch/<your address>/candidate.cpp and compare it with the original '
                                     '(tools/daocheck.py). full=true prints the whole aligned listing.',
     'input_schema': {'type': 'object', 'properties': {'full': {'type': 'boolean'}}, 'required': ['full'],
                      'additionalProperties': False}, 'strict': True},
    {'name': 'finish', 'description': 'End the task through tools/accept.py. result "match" files the candidate (it must '
                                      'MATCH); "giveup" records your best candidate and notes for the next agent. '
                                      'notes: one line on what made it match, or score, where it still differs, what '
                                      'you tried, what you suspect (a NAME: note if a library name cannot be right).',
     'input_schema': {'type': 'object', 'properties': {'result': {'type': 'string', 'enum': ['match', 'giveup']},
                                                       'notes': {'type': 'string'}},
                      'required': ['result', 'notes'], 'additionalProperties': False}, 'strict': True},
]

SYSTEM_HEAD = """You decompile one function of Dragon Age: Origins (DAOrigins.exe) into C++ that compiles to exactly the
same bytes, by trial and error against a checker. Below are the project's instructions (AGENTS.md) and what is known
about the compiler (docs/compiler_tips.md). In this harness you do not run shell commands: the packet is already in
your first message, `check` runs daocheck.py on your candidate, and `finish` runs accept.py (MATCH or give-up). Write
your candidate to scratch/<address>/candidate.cpp. Be brief in your text; spend your effort on the code.

"""


def system_prompt():
    return SYSTEM_HEAD + '# AGENTS.md\n\n' + (REPO / 'AGENTS.md').read_text(encoding='utf-8') + \
        '\n\n# docs/compiler_tips.md\n\n' + (REPO / 'docs' / 'compiler_tips.md').read_text(encoding='utf-8')


def run_py(args, timeout=300):
    p = subprocess.run([sys.executable] + args, cwd=REPO, capture_output=True, text=True, encoding='utf-8',
                       errors='replace', timeout=timeout, creationflags=BELOW_NORMAL)
    return (p.stdout + p.stderr).strip(), p.returncode


class Task:
    def __init__(self, addr, model, budget):
        self.addr, self.model, self.budget = addr, model, budget
        self.scratch = (REPO / 'scratch' / addr).resolve()
        self.checks = 0
        self.finished = None
        self.best = None

    def path(self, p, write=False):
        q = (REPO / p).resolve()
        if not str(q).startswith(str(REPO.resolve())):
            raise ValueError('outside the repository')
        if q.name == '.env' or q.suffix.lower() in ('.exe', '.dll', '.obj', '.pdb'):
            raise ValueError('not readable')
        if write and not str(q).startswith(str(self.scratch)):
            raise ValueError('you may only write under scratch/%s/' % self.addr)
        return q

    def tool(self, name, inp):
        if self.checks >= self.budget and name not in ('finish', 'read_file'):
            return 'Check budget used up (%d). Call finish now: "match" if the last check matched, else "giveup" with notes.' % self.budget, True
        try:
            if name == 'read_file':
                t = self.path(inp['path']).read_text(encoding='utf-8', errors='replace')
                return (t if len(t) < 60000 else t[:60000] + '\n... (cut at 60000 characters)'), False
            if name == 'list_dir':
                d = self.path(inp['path'])
                return '\n'.join(sorted(x.name + ('/' if x.is_dir() else '') for x in d.iterdir())[:300]), False
            if name == 'write_file':
                q = self.path(inp['path'], write=True)
                q.parent.mkdir(parents=True, exist_ok=True)
                q.write_text(inp['content'], encoding='utf-8')
                return 'wrote %d characters' % len(inp['content']), False
            if name == 'edit_file':
                q = self.path(inp['path'], write=True)
                t = q.read_text(encoding='utf-8')
                n = t.count(inp['old_text'])
                if n != 1:
                    return 'old_text occurs %d times; it must occur exactly once' % n, True
                q.write_text(t.replace(inp['old_text'], inp['new_text']), encoding='utf-8')
                return 'edited', False
            if name == 'check':
                self.checks += 1
                args = [str(REPO / 'tools' / 'daocheck.py'), str(self.scratch / 'candidate.cpp')] + (['--full'] if inp.get('full') else [])
                for _ in range(10):  # a traceback from inside tools/ is the checker's fault (say, mid-edit): wait it out
                    out, _ = run_py(args)
                    if 'Traceback (most recent call last)' not in out or 'tools' not in out:
                        break
                    time.sleep(30)
                else:
                    self.checks -= 1
                    return 'The checker itself is failing right now (not your code). Call finish with "giveup" and the note "TOOL: checker outage".', True
                head = out.split('\n', 1)[0]
                left = self.budget - self.checks
                return out[:30000] + '\n[check %d of %d%s]' % (self.checks, self.budget, '' if left else '; budget used: call finish'), False
            if name == 'finish':
                args = [str(REPO / 'tools' / 'accept.py'), str(self.scratch / 'candidate.cpp'), '--model', LABELS.get(self.model, self.model),
                        '--checks', str(self.checks), '--notes', inp['notes'][:2000]]
                if inp['result'] == 'giveup':
                    args.append('--giveup')
                out, code = run_py(args)
                if code == 0:
                    self.finished = inp['result']
                    return out + '\nDone. Reply with one line: RESULT %s %s %d, then any tool problem (short).' % (
                        self.addr, inp['result'].upper(), self.checks), False
                return out + '\n(not accepted: keep working, or finish with "giveup")', True
        except Exception as e:  # a bad path or a tool failure goes back to the agent, not up the stack
            return 'error: %s' % e, True
        return 'unknown tool', True


def work(client, addr, name, size, model, budget=None, max_turns=60, effort=None, log=None):
    """Run one agent on addr (see _work); a crash comes back with its traceback, so its cause is in the log."""
    import traceback
    try:
        return _work(client, addr, name, size, model, budget, max_turns, effort, log)
    except Exception:
        raise RuntimeError(traceback.format_exc()[-900:])


def _work(client, addr, name, size, model, budget=None, max_turns=60, effort=None, log=None):
    """Run one agent on addr. Returns dict(result_text, cost_usd, usage, turns, finished, checks)."""
    model = MODELS.get(model, model)
    budget = budget or (25 if size <= 200 else 40)
    for attempt in range(3):  # under load packet.py can fail transiently: retry, and say why if it keeps failing
        out, code = run_py([str(REPO / 'tools' / 'packet.py'), addr])
        p = REPO / 'scratch' / addr / 'packet.md'
        if code == 0 and p.exists():
            break
        time.sleep(3)
    else:
        raise RuntimeError('packet.py failed (exit %s): %s' % (code, out[-600:]))
    packet = p.read_text(encoding='utf-8', errors='replace')
    task = Task(addr, model, budget)
    first = ('Your function is %s (%s, %d bytes). Check budget: %d. Its packet follows; the starter candidate is at '
             'scratch/%s/candidate.cpp.\n\n%s' % (addr, name, size, budget, addr, packet))
    messages = [{'role': 'user', 'content': first}]
    system = [{'type': 'text', 'text': system_prompt(), 'cache_control': {'type': 'ephemeral'}}]
    usage = dict(input_tokens=0, output_tokens=0, cache_read_input_tokens=0, cache_creation_input_tokens=0)
    text, turns = '', 0
    kw = {}
    if effort:
        kw['output_config'] = {'effort': effort}
    import anthropic
    while turns < max_turns:
        turns += 1
        resp = None
        for attempt in range(8):  # a rate limit or overload costs time, not the agent's progress: wait, same request
            try:
                resp = client.messages.create(model=model, max_tokens=16000, system=system, tools=TOOLS,
                                              messages=messages, cache_control={'type': 'ephemeral'}, **kw)
                break
            except anthropic.BadRequestError as e:
                text = 'API error (bad request): %s' % e.message
                break
            except anthropic.RateLimitError as e:
                text = 'API error: %s' % getattr(e, 'message', e)
                if 'credit' in text.lower():
                    break
                time.sleep(min(120, 15 * (attempt + 1)))
            except anthropic.APIStatusError as e:
                text = 'API error: %s' % getattr(e, 'message', e)
                if e.status_code < 500:
                    break
                time.sleep(min(120, 15 * (attempt + 1)))
            except anthropic.APIConnectionError as e:
                text = 'API error: %s' % e
                time.sleep(min(120, 15 * (attempt + 1)))
        if resp is None:
            break
        for k in usage:
            usage[k] += getattr(resp.usage, k, 0) or 0
        messages.append({'role': 'assistant', 'content': resp.content})
        text = '\n'.join(b.text for b in resp.content if b.type == 'text') or text
        if resp.stop_reason == 'refusal':
            text += '\n(refused)'
            break
        calls = [b for b in resp.content if b.type == 'tool_use']
        if not calls:
            if task.finished:
                break
            messages.append({'role': 'user', 'content': 'You have not called finish yet. Continue, or call finish.'})
            continue
        results = []
        for b in calls:
            r, err = task.tool(b.name, b.input)
            results.append({'type': 'tool_result', 'tool_use_id': b.id, 'content': r, 'is_error': err})
        messages.append({'role': 'user', 'content': results})
    p = PRICES.get(model, (0, 0, 0, 0))
    cost = (usage['input_tokens'] * p[0] + usage['output_tokens'] * p[1] + usage['cache_read_input_tokens'] * p[2]
            + usage['cache_creation_input_tokens'] * p[3]) / 1e6
    return dict(result_text=text, cost_usd=cost, usage=usage, turns=turns, finished=task.finished, checks=task.checks)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('address')
    ap.add_argument('--model', default='haiku')
    a = ap.parse_args()
    import anthropic
    sys.path.insert(0, str(REPO / 'tools'))
    from drive import dotenv
    key = os.environ.get('ANTHROPIC_API_KEY') or dotenv(REPO / '.env').get('ANTHROPIC_API_KEY')
    client = anthropic.Anthropic(api_key=key, max_retries=5)
    addr = '0x%08X' % int(a.address, 16)
    t = daodb.table().get(int(addr, 16), {})
    t0 = time.time()
    r = work(client, addr, t.get('name', ''), daodb.extent(int(addr, 16)) or 0, a.model)
    print('%s %s checks=%d turns=%d $%.4f %.0fs' % (addr, r['finished'], r['checks'], r['turns'], r['cost_usd'], time.time() - t0))
    print(r['usage'])
    print(r['result_text'][:1500])


if __name__ == '__main__':
    raise SystemExit(main())
