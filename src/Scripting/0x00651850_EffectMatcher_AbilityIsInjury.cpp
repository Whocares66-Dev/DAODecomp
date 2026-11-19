// Candidate for 0x00651850 EffectMatcher::AbilityIsInjury.

class EffectMatcher {
public:
    int pad0[17];
    int unk44;
    static int __stdcall AbilityIsInjury(void* effect, int unused);
};

// FUNCTION: 0x00651850
int __stdcall EffectMatcher::AbilityIsInjury(void* effect, int unused)
{
    EffectMatcher* e = (EffectMatcher*)effect;
    if (e->unk44 > 500000 && e->unk44 < 0x7a184) {
        return 1;
    }
    return 0;
}
