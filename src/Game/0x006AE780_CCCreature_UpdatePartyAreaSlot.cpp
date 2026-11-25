#include "SmartData/Attribute.h"
// Candidate for 0x006AE780 CCCreature::UpdatePartyAreaSlot.



class Vector3 {
public:
    float x, y, z;
    Vector3() {}
    Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
    static bool NotEquals(const Vector3* a, const Vector3* b);
};

#include <xmmintrin.h>
class Vector4f {
public:
    float x, y, z, w;
};

class CCParty {
public:
    bool IsSelected(unsigned int id);
    int IsInParty(unsigned int id);
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void ReleaseAnimationState();
    virtual int IsDead();

    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr4;      // 0x004
    char pad1[0xA14 - 0x014];
    int pooledVfxHandle;             // 0xA14
    char pad2[0xA20 - 0xA18];
    Vector4f areaSlotPosition;       // 0xA20

    void ReserveAreaSlot(Vector4f* a, const Vector3& b);
    void ReleaseAreaSlot();
    bool GetMoveToLocationTarget(float* targetOut);
    void UpdatePartyAreaSlot();
};

// FUNCTION: 0x006AE780
void CCCreature::UpdatePartyAreaSlot()
{
    CCParty* party = g_clientExoApp->GetParty();
    bool inParty = g_clientExoApp->GetParty()->IsInParty(attr4.Get()) == 1;
    bool selected = inParty && party->IsSelected(attr4.Get());
    struct Locals { Vector4f pos; Vector3 zero; };
    __declspec(align(16)) Locals loc;
    Vector4f& pos = loc.pos;
    Vector3& zero = loc.zero;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    if (!inParty || !selected || IsDead() || !GetMoveToLocationTarget(&pos.x))
    {
        if (pooledVfxHandle != -1)
        {
            ReleaseAreaSlot();
        }
        return;
    }
    if (pooledVfxHandle != -1)
    {
        if (Vector3::NotEquals((const Vector3*)&areaSlotPosition, (const Vector3*)&pos))
        {
            ReleaseAreaSlot();
            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            ReserveAreaSlot(&pos, zero);
            goto store;
        }
        if (pooledVfxHandle != -1)
        {
            goto store;
        }
    }
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    ReserveAreaSlot(&pos, zero);
store:
    *(__m128*)&areaSlotPosition = *(__m128*)&pos;
}
