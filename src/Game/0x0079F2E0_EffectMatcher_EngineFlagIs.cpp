// Candidate for 0x0079F2E0 EffectMatcher::EngineFlagIs.

class CDataArrays {
public:
    int GetFlag(int index);
};

class EffectMatcher {
public:
    int pad0[21];
    CDataArrays dataArrays;
    static bool __stdcall EngineFlagIs(EffectMatcher* self, int flagIndex);
};

// FUNCTION: 0x0079F2E0
bool __stdcall EffectMatcher::EngineFlagIs(EffectMatcher* self, int flagIndex)
{
    return self->dataArrays.GetFlag(flagIndex) == 1;
}
