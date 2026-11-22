// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4: zero bytes differ; checker reports 41 versus 36 bytes because the original has discontiguous ranges and omits the intervening epilogue. Size optimization reproduces all displayed instructions and both references; noreturn changes the branch and epilogue, while local, type, and control-flow variants preserve the size mismatch. Suspect incorrect function ranges or size accounting in the checker.
extern "C" int __cdecl _controlfp_s(unsigned*, unsigned, unsigned);
extern "C" void __cdecl _invoke_watson(const wchar_t*, const wchar_t*, const wchar_t*, unsigned, unsigned);
#pragma optimize("s", on)
// FUNCTION: 0x008EF39A
void _setdefaultprecision() {
    if (_controlfp_s(0, 0x10000, 0x30000) != 0)
        _invoke_watson(0, 0, 0, 0, 0);
}

