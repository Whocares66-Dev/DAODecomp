// Candidate for 0x00742D10 EffectMatcher::VfxIs. Check: python tools/daocheck.py <this file>

class CDataArrays {
public:
    int GetInteger(int index);
};

class EffectMatcher {
public:
    int pad0[21];
    CDataArrays arrays;
    static bool __stdcall VfxIs(void* effect, int value);
};

// FUNCTION: 0x00742D10
bool __stdcall EffectMatcher::VfxIs(void* effect, int value)
{
    EffectMatcher* self = (EffectMatcher*)effect;
    return self->arrays.GetInteger(2) == value;
}
