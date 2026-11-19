// Candidate for 0x00651830 EffectMatcher::IgnoreDeathIs. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CGameEffect {
public:
    int GetIgnoreDeath();
};

class EffectMatcher {
public:
    int pad0[18];
    int unk48;
    static bool __stdcall IgnoreDeathIs(CGameEffect* effect, int value);
};

// FUNCTION: 0x00651830
bool __stdcall EffectMatcher::IgnoreDeathIs(CGameEffect* effect, int value)
{
    return effect->GetIgnoreDeath() == value;
}
