// Candidate for 0x006517F0 EffectMatcher::AbilityIs. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class EffectMatcher {
public:
    char pad0[0x44];
    int abilityId;
    static bool __stdcall AbilityIs(EffectMatcher* self, int id);
};

// FUNCTION: 0x006517F0
bool __stdcall EffectMatcher::AbilityIs(EffectMatcher* self, int id) {
    return self->abilityId == id;
}
