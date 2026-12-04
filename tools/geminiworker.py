#!/usr/bin/env python3
"""One decompilation agent on Google's Gemini API: the counterpart of tools/apiworker.py (same entry point, same
tools, same pinning, same system prompt, same finish/accept behaviour and check budget), for when a Gemini
subscription runs out. REST over urllib, function calling, no extra packages.

usage (one function, for trying it): python tools/geminiworker.py 0x004517F0 [--model gemini-4-hydrogen]

The key is GEMINI_API_KEY from the environment or the repository's .env. Tools and their implementations are
apiworker's (apiworker.Task); only the wire format differs:
  tool schema   apiworker.TOOLS -> tools[0].functionDeclarations (additionalProperties/strict dropped)
  assistant     the model's own content (parts, including any thoughtSignature) is appended to `contents` unchanged
  tool results  one user turn of functionResponse parts {name, response: {result|error: text}}, in call order
"""

import argparse
import json
import os
import re
import sys
import time
import urllib.error
import urllib.request
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import apiworker  # noqa: E402
import daodb  # noqa: E402

REPO = daodb.REPO
MODELS = {
    "hydrogen": "gemini-4-hydrogen",
    "neon": "gemini-4-neon",
    "argon": "gemini-4-argon",
}
# $ per million tokens: input, output (candidates + thinking), cached input.
# TODO: prices of the gemini-4 models could not be confirmed; 0.0 means cost_usd is reported as 0.
PRICES = {
    "gemini-4-hydrogen": (0.0, 0.0, 0.0),
    "gemini-4-neon": (0.0, 0.0, 0.0),
    "gemini-4-argon": (0.0, 0.0, 0.0),
}
ENDPOINT = "https://generativelanguage.googleapis.com/v1beta/models/%s:generateContent"

# accept.py --model label: one word, like drive.py's 'agy:<model>'. apiworker.Task.finish looks the label up in
# apiworker.LABELS (module-level), so register ours there (in this process only).
for _m in ("gemini-4-hydrogen", "gemini-4-neon", "gemini-4-argon"):
    apiworker.LABELS.setdefault(_m, "gemini-api:" + _m)


def _schema(s):
    """JSON schema of an apiworker tool -> the OpenAPI subset Gemini accepts."""
    if isinstance(s, dict):
        return {k: _schema(v) for k, v in s.items() if k != "additionalProperties"}
    return s


DECLARATIONS = [
    {
        "name": t["name"],
        "description": t["description"],
        "parameters": _schema(t["input_schema"]),
    }
    for t in apiworker.TOOLS
]


def api_key():
    key = os.environ.get("GEMINI_API_KEY")
    if not key:
        from drive import dotenv  # same parser as the pipeline's

        key = dotenv(REPO / ".env").get("GEMINI_API_KEY")
    if not key:
        raise RuntimeError("GEMINI_API_KEY is neither in the environment nor in .env")
    return key


class ApiError(Exception):
    def __init__(self, status, message, retry_after=None):
        super().__init__(message)
        self.status, self.message, self.retry_after = status, message, retry_after


def post(model, body, key, timeout=600):
    req = urllib.request.Request(
        ENDPOINT % model,
        data=json.dumps(body).encode("utf-8"),
        headers={"Content-Type": "application/json", "x-goog-api-key": key},
    )
    try:
        with urllib.request.urlopen(req, timeout=timeout) as r:
            return json.loads(r.read().decode("utf-8"))
    except urllib.error.HTTPError as e:
        raw = e.read().decode("utf-8", "replace")
        msg, delay = raw[:600], None
        try:
            err = json.loads(raw)["error"]
            msg = "%s: %s" % (err.get("status", e.code), err.get("message", ""))
            for d in err.get("details", []):
                m = re.match(r"([\d.]+)s$", str(d.get("retryDelay", "")))
                if m:
                    delay = float(m.group(1))
        except Exception:
            pass
        raise ApiError(e.code, msg, delay) from e
    except (urllib.error.URLError, TimeoutError, ConnectionError, OSError) as e:
        raise ApiError(0, "connection: %s" % e) from e


def work(
    client, addr, name, size, model, budget=None, max_turns=60, effort=None, log=None
):
    """Run one agent on addr (client is unused: the key comes from the environment). Same return as apiworker.work."""
    import traceback

    try:
        return _work(addr, name, size, model, budget, max_turns, effort)
    except Exception as exc:
        raise RuntimeError(traceback.format_exc()[-900:]) from exc


def _work(addr, name, size, model, budget, max_turns, effort):
    model = MODELS.get(model, model)
    budget = budget or (25 if size <= 200 else 40)
    key = api_key()
    task = apiworker.Task(addr, model, budget)
    packet = apiworker.prepare_packet(task, addr, None)
    first = (
        (
            task.instructions
            if task.plan
            else "Decompile %s (%s). Budget %d checks." % (addr, name, budget)
        )
        + "\n"
        + packet
    )
    contents = [{"role": "user", "parts": [{"text": first}]}]
    # effort: Gemini's thinking config (thinkingBudget / thinkingLevel) is not documented for the gemini-4 models
    # here, and a wrong field is a 400, so effort is ignored.
    body = {
        "systemInstruction": {"parts": [{"text": apiworker.system_prompt(task)}]},
        "tools": [
            {
                "functionDeclarations": [
                    dict(
                        name=t["name"],
                        description=t["description"],
                        parameters=_schema(t["input_schema"]),
                    )
                    for t in apiworker.task_tools(task)
                ]
            }
        ],
        "toolConfig": {"functionCallingConfig": {"mode": "AUTO"}},
        "generationConfig": {"maxOutputTokens": 32000},
    }
    usage = dict(
        input_tokens=0,
        output_tokens=0,
        cache_read_input_tokens=0,
        cache_creation_input_tokens=0,
    )
    text, turns = "", 0
    while turns < max_turns:
        turns += 1
        body["contents"] = contents
        resp = None
        quota_hits = 0
        for attempt in range(
            8
        ):  # a rate limit or overload costs time, not the agent's progress
            try:
                resp = post(model, body, key)
                break
            except ApiError as e:
                low = e.message.lower()
                text = "API error: %s" % e.message
                if e.status == 429 and "quota" in low:
                    quota_hits += 1
                    # a per-minute limit clears in seconds; a daily one (or a long retryDelay) does not
                    if (
                        quota_hits >= 3
                        or (e.retry_after or 0) > 120
                        or re.search(r"per day|daily|billing|plan", low)
                    ):
                        text = (
                            "rate limited: gemini-api usage limit: %s" % e.message[:300]
                        )
                        break
                    time.sleep(min(120, max(e.retry_after or 0, 15 * quota_hits)))
                elif e.status in (429, 500, 503, 0):
                    time.sleep(min(120, max(e.retry_after or 0, 15 * (attempt + 1))))
                else:
                    break  # 400, 403 ...: not worth repeating
        if resp is None:
            break
        um = resp.get("usageMetadata", {})
        cached = um.get("cachedContentTokenCount", 0) or 0
        usage["input_tokens"] += (um.get("promptTokenCount", 0) or 0) - cached
        usage["output_tokens"] += (um.get("candidatesTokenCount", 0) or 0) + (
            um.get("thoughtsTokenCount", 0) or 0
        )
        usage["cache_read_input_tokens"] += cached
        cand = (resp.get("candidates") or [{}])[0]
        if resp.get("promptFeedback", {}).get("blockReason") or cand.get(
            "finishReason"
        ) in ("SAFETY", "PROHIBITED_CONTENT", "BLOCKLIST", "SPII"):
            text = (text + "\n(refused)").strip()
            break
        parts = (cand.get("content") or {}).get("parts") or []
        if parts:
            contents.append({"role": "model", "parts": parts})
        text = (
            "\n".join(
                x["text"] for x in parts if x.get("text") and not x.get("thought")
            )
            or text
        )
        calls = [x["functionCall"] for x in parts if "functionCall" in x]
        if not calls:
            if task.finished:
                break
            nudge = "You have not called finish yet. Continue, or call finish."
            if (
                contents[-1]["role"] == "user"
            ):  # nothing from the model (malformed call, empty reply)
                contents[-1]["parts"].append({"text": nudge})
            else:
                contents.append({"role": "user", "parts": [{"text": nudge}]})
            continue
        results = []
        for c in calls:
            r, err = task.tool(c["name"], c.get("args") or {})
            results.append(
                {
                    "functionResponse": {
                        "name": c["name"],
                        "response": {"error" if err else "result": r},
                    }
                }
            )
        contents.append({"role": "user", "parts": results})
    p = PRICES.get(model, (0, 0, 0))
    cost = (
        usage["input_tokens"] * p[0]
        + usage["output_tokens"] * p[1]
        + usage["cache_read_input_tokens"] * p[2]
    ) / 1e6
    if task.plan and task.finished:
        text = "RESULT %s %s %d" % (addr, task.finished.upper(), task.checks)
    return dict(
        result_text=text,
        cost_usd=cost,
        usage=usage,
        turns=turns,
        finished=task.finished,
        checks=task.checks,
        notes=task.notes,
    )


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    ap.add_argument("address")
    ap.add_argument("--model", default="gemini-4-hydrogen")
    a = ap.parse_args()
    addr = "0x%08X" % int(a.address, 16)
    t = daodb.table().get(int(addr, 16), {})
    t0 = time.time()
    r = work(None, addr, t.get("name", ""), daodb.extent(int(addr, 16)) or 0, a.model)
    print(
        "%s %s checks=%d turns=%d $%.4f %.0fs"
        % (
            addr,
            r["finished"],
            r["checks"],
            r["turns"],
            r["cost_usd"],
            time.time() - t0,
        )
    )
    print(r["usage"])
    print(r["result_text"][:1500])


if __name__ == "__main__":
    raise SystemExit(main())
