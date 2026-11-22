#ifndef WIN32
#define WIN32
#endif
#define NxMat34 DAO_Excluded_NxMat34
#include <NxMat34.h>
#undef NxMat34
#include "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h"
#include <NxPhysics.h>
#include <new>

void* __cdecl operator_new(unsigned int size);

struct Vec3 { float x, y, z; };
struct Vec4i { int a, b, c, d; };
struct Mat34 {
    float r0, r1, r2, r3, r4, r5, r6, r7, r8;
    float p0, p1, p2;
};

class SdkObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual unsigned short vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual int vf18(unsigned int bit);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual Mat34* vf28(void* out);
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual unsigned short vf50();
    virtual void vf54();
    virtual float vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual int vf64();
    virtual void vf68();
    virtual int vf6C(int a);
    virtual void vf70();
    virtual char* vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual Vec4i* vf90(void* out);
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual Vec3* vfA0(Vec3* out);
};

class Physics {
public:
    SdkObject* sdk0;
    void* MakeTriggerBoxShapeDesc(float margin);
};

// FUNCTION: 0x0081C9B0
void* Physics::MakeTriggerBoxShapeDesc(float margin) {
    NxBoxShapeDesc* p = 0;
    NxBoxShapeDesc* result = 0;
    
    if (sdk0 == 0) return result;
    if (sdk0->vf6C(2) != 0) {
    SdkObject* s = sdk0;
    p = new NxBoxShapeDesc;
    union { Vec3 v; Vec4i q; } temp;
    Vec3* r = s->vfA0(&temp.v);
    p->dimensions.x = r->x;
    p->dimensions.y = r->y;
    p->dimensions.z = r->z;
    float x = p->dimensions.x;
    p->dimensions.x = x + margin;
    result = p;
    p->dimensions.y += margin;
    p->dimensions.z += margin;
    Mat34 mb;
    Mat34* m = sdk0->vf28(&mb);
    p->localPose = *(NxMat34*)m;
    p->shapeFlags = 0;
    for (unsigned int i = 0; i < 0x20; ++i) {
        if (sdk0->vf18(1u << i) != 0) {
            p->shapeFlags |= 1u << i;
        }
    }
    p->group = (short)sdk0->vf0C();
    p->materialIndex = (short)sdk0->vf50();
    p->ccdSkeleton = (NxCCDSkeleton*)sdk0->vf64();
    p->density = 0.0f;
    p->mass = 0.0f;
    p->skinWidth = sdk0->vf58();
    p->userData = 0;
    p->name = 0;
    if (sdk0->vf74() != 0) {
        const char* a = sdk0->vf74();
        const char* e = a + 1;
        char c;
        do {
            c = *a;
            ++a;
        } while (c != 0);
        p->name = (char*)operator_new((unsigned int)(a - e) + 1);
        if (p->name != 0) {
            const char* src = sdk0->vf74();
            char* d = (char*)p->name;
            do {
                c = *src;
                *d = c;
                ++src;
                ++d;
            } while (c != 0);
        }
    }
    Vec4i* q = sdk0->vf90(&temp.q);
    p->groupsMask.bits0 = q->a;
    p->groupsMask.bits1 = q->b;
    p->groupsMask.bits2 = q->c;
    p->groupsMask.bits3 = q->d;
    }
    return result;
}

