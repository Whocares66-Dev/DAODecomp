// best attempt, score 4 (0 = match), Claude Sonnet: Constructor bytes MATCH (0 bytes differ, score 4) when MarkStaticsInitialized is defined in the same TU as a NON-static member (__declspec(noinline), body touches a global): VC then knows ecx is preserved and skips the esi save. Static member or free function gives mov eax,ecx first (score 15); empty body gets inlined. Remaining: the callee body at 0x79F110 differs (checker compares it, 8-10 bytes); real body unknown. Tried g=1 (int, bool) and g|=1. Next: guess the real body (16-byte slot, ret-terminated, preserves ecx), or ask for a way to see 0x79F110 bytes.
// Candidate for 0x0079F120 EffectsManager::EffectsManager. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class EffectsManager {
public:
    EffectsManager();
    void MarkStaticsInitialized();
    void** applyHandlers;
    void** removeHandlers;
};

extern int g_staticsInitialized;

__declspec(noinline) void EffectsManager::MarkStaticsInitialized()
{
    g_staticsInitialized |= 1;
}

// FUNCTION: 0x0079F120
EffectsManager::EffectsManager()
{
    MarkStaticsInitialized();
    applyHandlers = 0;
    removeHandlers = 0;
}
