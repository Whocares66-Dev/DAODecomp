#include <xmmintrin.h>
#include <intrin.h>

namespace ECBase {
class ECString {
public:
    ECString* Assign(const wchar_t* s);
};
}

class GameModeExplore {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20();
    virtual int vf21(int x);
    void ResetAbilityTargeting();
    int unk10;
    int unk14;
    float unk18;
    float unk1C;
    __m128 v20;
    __m128 v30;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    ECBase::ECString unk68;
};

// FUNCTION: 0x0070AB60
void GameModeExplore::ResetAbilityTargeting()
{
    vf21(0);
    float z = 0.0f;
    unk18 = z;
    unk1C = z;
    unk40 = 0;
    float t[4];
    t[0] = z;
    unk44 = 0;
    t[1] = z;
    unk50 = -1;
    t[2] = z;
    unk4C = 0;
    unk10 = 0;
    __m128 a = _mm_load_ps(t);
    t[0] = z;
    t[1] = z;
    _ReadWriteBarrier();
    unk14 = 0;
    v20 = a;
    *(volatile float*)&t[2] = z;
    _mm_store_ps((float*)&v30, _mm_load_ps(t));
    unk54 = 0;
    unk5C = 0;
    unk60 = -1;
    unk64 = -1;
    unk68.Assign(L"");
}



