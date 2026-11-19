// Candidate for 0x006953E0 EffectMatcher::InvalidWordIs. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class EffectMatcher {
public:
    int pad0[18];
    int unk48;
    static bool __stdcall InvalidWordIs(EffectMatcher* self, int value);
};

// FUNCTION: 0x006953E0
bool __stdcall EffectMatcher::InvalidWordIs(EffectMatcher* self, int value)
{
    return self->unk48 == value;
}
