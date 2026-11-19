// Candidate for 0x00838CF0 Physics::TriggerEventObjImp::ReadShape.
#include <xmmintrin.h>

class PhysicsObjectStandIn {
public:
    virtual void vf00();
    virtual PhysicsObjectStandIn* vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual float* vf0A(void* out);
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual unsigned short vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual bool vf1D();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual int* vf24(void* out);
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf2A();
    virtual void vf2B();
    virtual void vf2C();
    virtual void vf2D();
    virtual void vf2E();
    virtual void vf2F();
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
    virtual float* vf3A(void* out);
};

namespace Physics {
float* ToNxVec3(float* dst, const float* src);

class TriggerEventObj {
public:
    virtual ~TriggerEventObj();
    virtual void ReadShape() = 0;
    virtual void* GetActorUserData() = 0;
};

class TriggerEventObjImp : public TriggerEventObj {
public:
    virtual void ReadShape();
    virtual void* GetActorUserData();
    int pad4[3];
    struct Inner {
        int unk0;
        void* unk4;
    };
    Inner* unk10;
    int pad14[3];
    __declspec(align(16)) struct Vec4 {
        float x, y, z, w;
    } unk20;
    unsigned unk30;
    int unk34;
    int pad38[2];
    Vec4 unk40;
    PhysicsObjectStandIn* unk50;
};
}

// FUNCTION: 0x00838CF0
void Physics::TriggerEventObjImp::ReadShape()
{
    unk10 = (Inner*)unk50->vf01();
    unk30 = unk50->vf01()->vf16();
    struct Out3 {
        int a, b, c;
    } out1;
    Vec4 v1;
    if (unk50->vf01()->vf1D()) {
        float* r = unk50->vf01()->vf3A(&out1);
        _mm_store_ps((float*)&unk20, *(__m128*)ToNxVec3((float*)&v1, r));
    } else {
        unk20.x = 0.0f;
        unk20.y = 0.0f;
        unk20.z = 0.0f;
    }
    unk34 = *unk50->vf24(&v1);
    float* r2 = unk50->vf01()->vf0A(&out1);
    _mm_store_ps((float*)&unk40, *(__m128*)ToNxVec3((float*)&v1, r2));
}
