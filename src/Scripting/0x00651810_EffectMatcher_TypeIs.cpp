// Candidate for 0x00651810 EffectMatcher::TypeIs. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct EffectMatcher {
    char pad0[0x24];
    int type;
    static bool __stdcall TypeIs(EffectMatcher* self, int t);
};

// FUNCTION: 0x00651810
bool __stdcall EffectMatcher::TypeIs(EffectMatcher* self, int t)
{
    return self->type == t;
}
