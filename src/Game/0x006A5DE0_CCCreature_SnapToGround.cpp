#include <math.h>

namespace Math {
class CollisionOutputParameter {
public:
    virtual ~CollisionOutputParameter() {}
    virtual void Reset();
    int pad[15];
};
}
class CWalkHitInfo : public Math::CollisionOutputParameter {
public:
    int unk40, unk44;
    CWalkHitInfo();
};

__declspec(align(16)) struct Vector3 { float x, y, z; };

class CCArea {
public:
    float GroundHeight(float* pos, void* found, void* outPoint);
    unsigned char RaycastAllSegmentWalk(float* pos, float* start, float* a80, float* a0, CWalkHitInfo* hit);
};

class CCObject {
public:
    virtual void Dummy();
    void RefreshGroundCache();
};

class CCCreature : public CCObject {
public:
    virtual void Dummy();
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
    virtual CCArea* GetArea();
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
    virtual float GetHeight(int a);

    int pad0[0x120 / 4 - 1];
    float pos120[2];      // 0x120
    float f128;           // 0x128
    int pad1[(0x1C0 - 0x12C) / 4];
    float groundHeight;   // 0x1c0

    void SnapToGround(float* position);
};

// FUNCTION: 0x006A5DE0
void CCCreature::SnapToGround(float* position)
{
    if (GetArea() != 0)
    {
        ((CCObject*)this)->RefreshGroundCache();
        float fVar1 = groundHeight;
        volatile float z = f128;
        position[2] = z;
        position[2] = GetArea()->GroundHeight(position, 0, 0);
        float h = GetHeight(0);
        float diff = position[2] - fVar1;
        if (fabs(diff) > h)
        {
            CWalkHitInfo hit;
            Vector3 a0;
            Vector3 start;
            start.x = position[0];
            start.y = position[1];
            Vector3 a80;
            a80.x = 0; a80.y = 0; a80.z = 0;
            a0.x = 0; a0.y = 0; a0.z = 0;
            start.z = h + fVar1;
            unsigned char r = GetArea()->RaycastAllSegmentWalk(pos120, &start.x, &a80.x, &a0.x, &hit);
            if (r == 0)
            {
                position[2] = fVar1;
            }
        }
    }
}
