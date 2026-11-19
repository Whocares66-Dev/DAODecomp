// Candidate for 0x006517D0 EffectMatcher::CreatorIs. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct Effect {
    int pad0[0x40 / 4];
    int creator;
};

class EffectMatcher {
public:
    static bool __stdcall CreatorIs(void* effect, int value);
};

// FUNCTION: 0x006517D0
bool __stdcall EffectMatcher::CreatorIs(void* effect, int value)
{
    return ((Effect*)effect)->creator == value;
}
