// Candidate for 0x0079F2C0 EffectMatcher::IsSync. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CGameEffect {
public:
    bool IsSync();
};

class EffectMatcher {
public:
    static bool __stdcall IsSync(CGameEffect* effect, int value);
};

// FUNCTION: 0x0079F2C0
bool __stdcall EffectMatcher::IsSync(CGameEffect* effect, int value)
{
    return effect->IsSync() == true;
}
