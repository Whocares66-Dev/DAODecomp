// Candidate for 0x006517B0 EffectMatcher::IdIs. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class EffectMatcher {
public:
    static bool __stdcall IdIs(void* effect, int value);
};

struct EffectData {
    int pad0[8];
    int id;
};

// FUNCTION: 0x006517B0
bool __stdcall EffectMatcher::IdIs(void* effect, int value)
{
    return static_cast<EffectData*>(effect)->id == value;
}
