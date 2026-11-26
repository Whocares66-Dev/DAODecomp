// Candidate for 0x00695400 EffectMatcher::DurationTypeIs. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct EffectMatcher {
    int pad0[10];
    int unk28;
    static bool __stdcall DurationTypeIs(EffectMatcher* self, int type);
};

// FUNCTION: 0x00695400
bool __stdcall EffectMatcher::DurationTypeIs(EffectMatcher* self, int type) {
    return self->unk28 == type;
}
