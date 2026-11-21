// Candidate for 0x006A8D60 CCCreature::IsStillPerceived.

#include <xmmintrin.h>

namespace Math {
class Vector4f {
public:
    float x, y, z, w;
    static float __cdecl Distance2D(const Vector4f* a, const Vector4f* b);
};
}

class CCArea;
class CRoom;
class CCCreatureStats {
public:
    char pad0[0x68];
    float perceptionRange;  // 0x68
};

namespace SmartData {
template<class T> class Attribute {
public:
    int pad[4];
    T Get();
};
}

class SEffectsHolder {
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
    virtual unsigned char IsActive();
};

class CCCreature;

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CRoom {
public:
    bool SeesRoom(CRoom* otherRoom);
};

class CCArea {
public:
    unsigned char LineOfSight(Math::Vector4f* from, Math::Vector4f* to, Math::Vector4f* hitPosition, int ignoreId, int flags);
};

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

    SmartData::Attribute<unsigned int> attr4;  // 0x4
    char pad0[0x70 - 0x14];
    SEffectsHolder effects;                        // 0x70
    char pad1[0x120 - 0x74];
    Math::Vector4f position;                    // 0x120
    char pad2[0x254 - 0x130];
    int areaId;                                 // 0x254
    char pad3[0x41C - 0x258];
    CRoom* room;                                // 0x41C
    char pad4[0x7C4 - 0x420];
    SmartData::Attribute<CCCreatureStats*> stats;  // 0x7C4

    bool IsStealthedHostileTo(int otherId);
    int IsStillPerceived(unsigned int id, int flag, int, CCArea* area, CRoom* room, const Math::Vector4f*, unsigned char* stealthed);
};

// FUNCTION: 0x006A8D60
int CCCreature::IsStillPerceived(unsigned int id, int flag, int, CCArea* area, CRoom* room, const Math::Vector4f*, unsigned char* stealthed)
{
    *stealthed = 0;
    if (area == 0 || room == 0)
        goto failed;
    CCCreature* other = g_clientExoApp->GetCreatureById(id);
    if (other == 0)
        goto failed;
    if (other->areaId != areaId)
        goto failed;
    CRoom* otherRoom = other->room;
    if (!room->SeesRoom(otherRoom))
        goto failed;
    if (IsDead())
        goto failed;
    if (other->effects.IsActive() != 1)
        goto failed;
    if (other->IsDead())
        goto failed;

    __declspec(align(16)) Math::Vector4f mine;
    __declspec(align(16)) Math::Vector4f theirs;
    *(__m128*)&mine = *(__m128*)&position;
    *(__m128*)&theirs = *(__m128*)&other->position;
    float dist = Math::Vector4f::Distance2D(&theirs, &mine);
    float range = stats.Get()->perceptionRange;
    if (flag != 0)
        range = 60.0f;
    if (!(dist < range))
        goto failed;
    if (other->IsStealthedHostileTo(attr4.Get()))
    {
        *stealthed = 1;
        goto failed;
    }
    if (flag) return 1;
    mine.z += 1.7999999523162842;
    theirs.z += 1.7999999523162842;
    if (area->LineOfSight(&mine, &theirs, 0, -1, 0x24)) return 1;
    goto failed;
failed: return 0;
}