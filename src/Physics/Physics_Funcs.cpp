#include "Physics/BoxShapePrototype.h"
#include "Physics/RigidBodyPrototype.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Physics/CapsuleShapePrototype.h"
#include "Physics/ActorUserRecord.h" // verified class header (tools/adopt.py)
#include <stddef.h>
#include "SmartData/Attribute.h"

// From src/Physics/0x005AFE40_Physics_CopyJointLimitSoftDesc.cpp
// Candidate for 0x005AFE40 Physics::CopyJointLimitSoftDesc. Check: python tools/daocheck.py <this file>

namespace Physics
{
void __stdcall CopyJointLimitSoftDesc(float* dest, float* src);
}

// FUNCTION: 0x005AFE40
void __stdcall Physics::CopyJointLimitSoftDesc(float* dest, float* src)
{
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    dest[3] = src[3];
}

// From src/Physics/0x005AFE70_Physics_CopyJointSpringDesc.cpp
// Candidate for 0x005AFE70 Physics::CopyJointSpringDesc.

namespace Physics
{
void __stdcall CopyJointSpringDesc(float* dest, float* src);
}

// FUNCTION: 0x005AFE70
void __stdcall Physics::CopyJointSpringDesc(float* dest, float* src)
{
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}

// From src/Physics/0x008187E0_Physics_GetGeodesicSphere.cpp
int __cdecl atexit(void(__cdecl* func)(void));

class GeodesicSphere
{
public:
    GeodesicSphere(int levels);
    ~GeodesicSphere();
    int unk0;
    int unk4;
};

namespace Physics
{
GeodesicSphere* GetGeodesicSphere();
}

// FUNCTION: 0x008187E0
GeodesicSphere* Physics::GetGeodesicSphere()
{
    static GeodesicSphere s_sphere(2);
    return &s_sphere;
}

// From src/Physics/0x0081C130_Physics_MakeBoxBodyPrototype.cpp
namespace Physics
{
void* __cdecl MakeBoxBodyPrototype(void* shapeArg, float* position, void* rotation);
}

// FUNCTION: 0x0081C130
void* __cdecl Physics::MakeBoxBodyPrototype(void* shapeArg, float* position, void* rotation)
{
    RigidBodyPrototype* body = 0;
    BoxShapePrototype* shape = new BoxShapePrototype((float*)shapeArg);
    __declspec(align(16)) Math::Vec4a pose;
    pose.x = position[0];
    pose.y = position[1];
    pose.z = position[2];
    pose.w = 1.0f;
    shape->SetPose(*(const IntVec4*)&pose, *(const Math::Vec4a*)rotation);
    body = new RigidBodyPrototype();
    ((Eclipse::IGraphicsInternal*)body)->Eclipse::IGraphicsInternal::RegisterObject((Graphics::IBaseObject*)shape);
    return body;
}

// From src/Physics/0x0081C210_Physics_MakeCapsuleBody.cpp
namespace Physics
{
Eclipse::IGraphicsInternal* MakeCapsuleBody(float radius, float height, float* pos, int flag);
}

// FUNCTION: 0x0081C210
Eclipse::IGraphicsInternal* Physics::MakeCapsuleBody(float radius, float height, float* pos, int flag)
{
    Eclipse::IGraphicsInternal* result = 0;
    CapsuleShapePrototype* shape = new CapsuleShapePrototype(radius, height);
    __declspec(align(16)) Math::Vec4a pose;
    pose.x = pos[0];
    pose.y = pos[1];
    pose.z = pos[2];
    pose.w = 1.0f;
    shape->SetPose(reinterpret_cast<const IntVec4&>(pose), *reinterpret_cast<const Math::Vec4a*>(flag));
    RigidBodyPrototype* body = new RigidBodyPrototype();
    reinterpret_cast<Eclipse::IGraphicsInternal*>(body)->Eclipse::IGraphicsInternal::RegisterObject(
        (Graphics::IBaseObject*)shape);
    return reinterpret_cast<Eclipse::IGraphicsInternal*>(body);
}

// From src/Physics/0x0081C490_Physics_GetControllerUser.cpp
struct PhysicsActorStandIn {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual short GetControllerKind();
    void* controllerUser;
};

namespace Physics
{
void* __cdecl GetControllerUser(void* actor);
}

// FUNCTION: 0x0081C490
void* __cdecl Physics::GetControllerUser(void* actor)
{
    PhysicsActorStandIn* a = (PhysicsActorStandIn*)actor;
    if (a != 0 && a->controllerUser != 0) {
        if (a->GetControllerKind() == 4) {
            return a->controllerUser;
        }
    }
    return 0;
}

// From src/Physics/0x0081C680_Physics_SetActorSoundMaterial.cpp
void* __cdecl operator new(size_t size);
inline void* __cdecl operator new(size_t, Physics::ActorUserRecord* record) throw()
{
    return record;
}

namespace Physics
{
class ActorObject
{
public:
    virtual void vf00() = 0;
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
    virtual void vf3C() = 0;
    virtual void vf40() = 0;
    virtual void vf44() = 0;
    virtual void vf48() = 0;
    virtual void vf4C() = 0;
    virtual void vf50() = 0;
    virtual void vf54() = 0;
    virtual short GetActorType() = 0;
    ActorUserRecord* userRec;
};

namespace Physics
{
    void __cdecl SetActorSoundMaterial(void* actor, int soundMaterial);
}
}

// FUNCTION: 0x0081C680
void __cdecl Physics::Physics::SetActorSoundMaterial(void* actor, int soundMaterial)
{
    if (actor != 0) {
        ActorObject* a = (ActorObject*)actor;
        if (a->GetActorType() != 4) {
            if (a->userRec == 0) {
                if (soundMaterial != 0) {
                    ActorUserRecord* r
                        = new ((ActorUserRecord*)operator new(sizeof(ActorUserRecord))) ActorUserRecord();
                    r->unkC = soundMaterial;
                    a->userRec = r;
                }
            } else {
                a->userRec->unkC = soundMaterial;
            }
        }
    }
}

// From src/Physics/0x0081C770_Physics_GetShapeVolume.cpp
namespace Physics
{
class ShapeData
{
public:
    int unk0;
    float volume;
};

class Shape
{
public:
    int unk0;
    ShapeData* data;
};

// FUNCTION: 0x0081C770
float __cdecl GetShapeVolume(Shape* shape)
{
    if (shape && shape->data) {
        return shape->data->volume;
    }
    return 10.0f;
}
}

// From src/Physics/0x0081C7B0_Physics_GetShapeOwner.cpp
// Candidate for 0x0081C7B0 Physics::GetShapeOwner

namespace Physics
{
// FUNCTION: 0x0081C7B0
void* __cdecl GetShapeOwner(void* shape)
{
    if (shape != 0) {
        void* link = *(void**)((char*)shape + 4);
        if (link != 0) {
            return *(void**)link;
        }
    }
    return 0;
}
}

// From src/Physics/0x0081C7D0_Physics_SetShapeVolume.cpp
namespace Physics
{
class ShapeUserRecord
{
public:
    ShapeUserRecord() throw();
    int unk0;
    float volume;
    int unk8;
};

class ShapeHolder
{
public:
    int unk0;
    ShapeUserRecord* userRecord;
};

namespace Physics
{
    void __cdecl SetShapeVolume(void* shape, float volume);
}
}

// FUNCTION: 0x0081C7D0
void __cdecl Physics::Physics::SetShapeVolume(void* shape, float volume)
{
    ::Physics::ShapeHolder* holder = (::Physics::ShapeHolder*)shape;
    if (holder) {
        if (holder->userRecord == 0) {
            if (volume != 10.0f) {
                ::Physics::ShapeUserRecord* rec = new ::Physics::ShapeUserRecord();
                rec->volume = volume;
                holder->userRecord = rec;
            }
        } else {
            holder->userRecord->volume = volume;
        }
    }
}

// From src/Physics/0x0081C940_Physics_DestroyShapeUserRecord.cpp
void operator delete(void*);

namespace Physics
{
// FUNCTION: 0x0081C940
void DestroyShapeUserRecord(void* shape)
{
    int** rec = (int**)((char*)shape + 4);
    if (shape != 0 && *rec != 0 && **rec != 0) {
        operator delete(*rec);
        *rec = 0;
    }
}
}

// From src/Physics/0x0081C970_Physics_GetActorObjectId.cpp
class ActorRef
{
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual short GetObjectKind();
    int* holder;
};

namespace Physics
{
unsigned int __cdecl GetActorObjectId(ActorRef* p);
}

// FUNCTION: 0x0081C970
unsigned int __cdecl Physics::GetActorObjectId(ActorRef* p)
{
    if (p != 0 && p->holder != 0) {
        if (p->GetObjectKind() == 4) {
            return ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                        SmartData::ObserverNotification>*)((char*)p->holder + 4))
                ->Get();
        }
        return (unsigned int)*p->holder;
    }
    return 0xffffffff;
}

// From src/Physics/0x00837640_Physics_ToNxJointProjectionMode.cpp
namespace Physics
{
// FUNCTION: 0x00837640
int __cdecl ToNxJointProjectionMode(int* mode)
{
    int v = *mode;
    if (v == 0)
        return v;
    if (v == 1)
        return v;
    return ((v != 2) - 1) & 2;
}
}

// From src/Physics/0x00837670_Physics_ToNxD6JointMotion.cpp
namespace Physics
{
// FUNCTION: 0x00837670
int __cdecl ToNxD6JointMotion(int* motion)
{
    if (*motion == 0)
        return 0;
    if (*motion == 1)
        return 1;
    if (*motion == 2)
        return 2;
    return 2;
}
}

// From src/Physics/0x00837690_Physics_ToNxEnum.cpp
namespace Physics
{
int ToNxEnum(int* p);
}
// FUNCTION: 0x00837690
int Physics::ToNxEnum(int* p)
{
    return *p;
}

// From src/Physics/0x008376A0_Physics_ToNxPlatform.cpp
namespace Physics
{
int __cdecl ToNxPlatform(int* platform);
}

// FUNCTION: 0x008376A0
int __cdecl Physics::ToNxPlatform(int* platform)
{
    switch (*platform) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    default:
        return 0xff;
    }
}

// From src/Physics/0x008376D0_Physics_ToNxControllerUpAxis.cpp
namespace Physics
{
int __cdecl ToNxControllerUpAxis(int* axis);
}

// FUNCTION: 0x008376D0
int __cdecl Physics::ToNxControllerUpAxis(int* axis)
{
    int v = *axis;
    switch (v) {
    case 0:
        return 2;
    case 1:
        return 1;
    case 2:
        return 2;
    default:
        return 0xff;
    }
}

// From src/Physics/0x00837700_Physics_ToNxControllerAction.cpp
namespace Physics
{
// FUNCTION: 0x00837700
int __cdecl ToNxControllerAction(int* action)
{
    switch (*action) {
    case 0:
        return 0;
    case 1:
        return 1;
    }
    return 0;
}
}

// From src/Physics/0x00837720_Physics_FromNxTriggerFlags.cpp
namespace Physics
{
unsigned int __cdecl FromNxTriggerFlags(unsigned int* flags);
}

// FUNCTION: 0x00837720
unsigned int __cdecl Physics::FromNxTriggerFlags(unsigned int* flags)
{
    unsigned int r = 0;
    unsigned int f = *flags;
    if (f & 1)
        r = 1;
    if (f & 4)
        r |= 2;
    if (f & 2)
        r |= 4;
    return r;
}

// From src/Physics/0x008377D0_Physics_FromNxControllersHit.cpp
namespace Physics
{
class NxControllerObject
{
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual int* GetHitValue();
};

struct NxControllersHitPair {
    NxControllerObject* first;
    NxControllerObject* second;
};
}

// FUNCTION: 0x008377D0
unsigned long long __cdecl FromNxControllersHit(void* hit)
{
    Physics::NxControllersHitPair* h = (Physics::NxControllersHitPair*)hit;
    int* a = h->first->GetHitValue();
    int* b = h->second->GetHitValue();
    union {
        unsigned long long v;
        struct {
            int lo;
            int hi;
        } s;
    } u;
    u.s.lo = *a;
    u.s.hi = *b;
    return u.v;
}

// From src/Physics/0x00837820_Physics_ToNxJointLimitDesc.cpp
namespace Physics
{
float* ToNxJointLimitDesc(float* out, const float* in);
}

// FUNCTION: 0x00837820
float* Physics::ToNxJointLimitDesc(float* out, const float* in)
{
    for (int i = 2; i >= 0; --i)
        out[i] = in[i];
    return out;
}

// From src/Physics/0x00837840_Physics_ToNxJointDriveDesc.cpp
namespace Physics
{
struct NxJointDriveDesc {
    unsigned int driveType;
    float spring;
    float damping;
    float forceLimit;
};
}

// FUNCTION: 0x00837840
void* __cdecl Physics_ToNxJointDriveDesc(void* out, void* in)
{
    Physics::NxJointDriveDesc* __restrict o = (Physics::NxJointDriveDesc*)out;
    Physics::NxJointDriveDesc* s = (Physics::NxJointDriveDesc*)in;
    o->spring = s->spring;
    o->driveType = s->driveType;
    o->damping = s->damping;
    o->forceLimit = s->forceLimit;
    return o;
}

// From src/Physics/0x00837860_Physics_ToNxJointLimitSoftDesc.cpp
// FUNCTION: 0x00837860
void* __cdecl Physics_ToNxJointLimitSoftDesc(void* out, void* in)
{
    float* __restrict d = (float*)out;
    const float* __restrict s = (const float*)in;
    d[0] = s[0];
    d[1] = s[1];
    d[3] = s[3];
    d[2] = s[2];
    return out;
}

// From src/Physics/0x00837880_Physics_ToNxMotorDesc.cpp
struct NxMotorIn {
    float x;
    float y;
    unsigned char flag;
};

struct NxMotorOut {
    float x;
    float y;
    unsigned int flag;
};

// FUNCTION: 0x00837880
void* __cdecl ToNxMotorDesc(void* __restrict out, void* __restrict in)
{
    NxMotorOut* o = (NxMotorOut*)out;
    const NxMotorIn* i = (const NxMotorIn*)in;
    o->y = i->y;
    o->x = i->x;
    o->flag = i->flag;
    return out;
}

// From src/Physics/0x008378A0_Physics_CopyNamedDesc.cpp
namespace Physics
{
void* __cdecl CopyNamedDesc(void* __restrict dst, const void* src);
}

// FUNCTION: 0x008378A0
void* __cdecl Physics::CopyNamedDesc(void* __restrict dst, const void* src)
{
    int* d = (int*)dst;
    const int* s = (const int*)src;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[12] = s[12];
    const char* str = (const char*)s[15];
    int t13 = s[13];
    int t14 = s[14];
    d[14] = 0;
    d[16] = 0;
    d[13] = t13;
    d[15] = t14;
    if (str != 0) {
        const char* p = str + 1;
        char c2;
        do {
            c2 = *str;
            ++str;
        } while (c2 != 0);
        char* buf = (char*)::operator new((unsigned int)(str - p + 1));
        d[16] = (int)buf;
        if (buf != 0) {
            const char* q = (const char*)s[15];
            char* o = buf;
            do {
                c2 = *q;
                *o = c2;
                ++q;
                ++o;
            } while (c2 != 0);
        }
    } else {
        *(volatile int*)&d[16] = 0;
    }
    return d;
}

// From src/Physics/0x00837A40_Physics_ToNxVec3.cpp
struct Vec3 {
    float x, y, z;
};
struct NxVec3 {
    float x, y, z;
    NxVec3() { }
    NxVec3(float a, float b, float c)
        : x(a)
        , y(b)
        , z(c)
    {
    }
};

namespace Physics
{
// FUNCTION: 0x00837A40
NxVec3 ToNxVec3(const Vec3& v)
{
    return NxVec3(v.x, v.y, v.z);
}
}

// From src/Physics/0x00837A60_Physics_ToNxExtendedVec3.cpp
namespace Physics
{

// FUNCTION: 0x00837A60
double* ToNxExtendedVec3(double* __restrict out, const float* __restrict in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    return out;
}

}

// From src/Physics/0x00837A80_Physics_ToNxVec3FromDoubles.cpp
namespace Physics
{
struct NxVec3 {
    float x, y, z;
    NxVec3() { }
    NxVec3(float a, float b, float c)
        : x(a)
        , y(b)
        , z(c)
    {
    }
};
NxVec3 ToNxVec3FromDoubles(const double* src);
}

// FUNCTION: 0x00837A80
Physics::NxVec3 Physics::ToNxVec3FromDoubles(const double* src)
{
    return NxVec3((float)src[0], (float)src[1], (float)src[2]);
}
