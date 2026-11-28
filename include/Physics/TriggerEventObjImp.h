#pragma once
#include "Physics/TriggerEventObj.h"

#include <xmmintrin.h>

class PhysicsObjectStandIn
{
  public:
    virtual void vf00();
    virtual PhysicsObjectStandIn *GetActor();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual float *GetGlobalPosition(void *out);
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
    virtual unsigned short GetGroup();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf1A();
    virtual void vf1B();
    virtual void vf1C();
    virtual bool IsDynamic();
    virtual void vf1E();
    virtual void vf1F();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual int *GetGroupsMask(void *out);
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
    virtual float *GetLinearVelocity(void *out);
};

namespace Physics
{
}

namespace Physics
{
struct TriggerEventObjImp : public Physics::TriggerEventObj
{
  public:
    virtual void ReadShape();         // override slot 1, matched, 0x00838CF0
    virtual void *GetActorUserData(); // override slot 2, matched, 0x00838E80
    struct Inner
    {
        int unk0;
        void *userData; // NxActor::userData
    };
    __declspec(align(16)) struct Vec4
    {
        float x, y, z, w;
    };
    char pad_0004[0xC];          // +0x0 unproven
    Inner *actor;                // +0x10 own, 2 files
    char pad_0014[0xC];          // +0x14 unproven
    Vec4 linearVelocity;         // +0x20 own, 1 files [type?]
    unsigned actorGroup;         // +0x30 own, 1 files [width from tsv]
    int groupsMaskBits0;         // +0x34 own, 1 files
    char pad_0038[0x8];          // +0x38 unproven
    Vec4 globalPosition;         // +0x40 own, 1 files [width from tsv]
    PhysicsObjectStandIn *shape; // +0x50 own, 1 files
};
} // namespace Physics
