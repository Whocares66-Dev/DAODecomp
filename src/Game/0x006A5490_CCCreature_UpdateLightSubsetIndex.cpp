#include "SmartData/Attribute.h"
#include <xmmintrin.h>
#include "Pathfinding/World.h"  // verified class header (tools/adopt.py)

struct __declspec(align(16)) Vec4Raw {
    float x, y, z, w;
};

struct __declspec(align(16)) Vec3f {
    float x, y, z;
};

struct Frame {
    Vec4Raw pos;
    Vec3f zero;
    void* volatile got;
};

namespace Pathfinding {

}

class CClientExoApp {
public:
    char pad0[0x118];
    Pathfinding::World* pathfindingWorld;  // 0x118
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
    virtual int GetArea();  // slot 40 (+0xA0)

    char pad0[0x110 - 4];
    Vec4Raw position;  // 0x120

    void SetLightSubsetIndex(int index);
    void UpdateLightSubsetIndex();
};

// FUNCTION: 0x006A5490
void CCCreature::UpdateLightSubsetIndex()
{
    int area = GetArea();
    if (area != 0)
    {
        Frame f;
        int subset = -1;
        f.zero.x = 0.0f;
        f.zero.y = 0.0f;
        f.zero.z = 0.0f;
        f.got = ((SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(area + 4))->Get();
        *(__m128*)&f.pos = *(__m128*)&position;
        g_clientExoApp->pathfindingWorld->GetCellData(&f.pos, 0, &subset);
        SetLightSubsetIndex(subset);
    }
}
