#include "Physics/ShapePrototype.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
#define NxMat34 DAO_Excluded_NxMat34
#include <NxMat34.h>
#undef NxMat34
#include <NxPhysics.h>
struct ShapeNameBuffer { int unk0; union { char* ptr; int buf[4]; } u; int size; unsigned cap; ShapeNameBuffer* FUN_004C3AE0(ShapeNameBuffer*); };

namespace Physics {
NxMat34 __cdecl ToNxMat34(const float*);
class PhysicsParticleActor { public: static bool __stdcall MakeSphereShapeDesc(NxShapeDesc**, ShapePrototype*); };
}
// FUNCTION: 0x0081AA80
bool __stdcall Physics::PhysicsParticleActor::MakeSphereShapeDesc(NxShapeDesc** out, ShapePrototype* proto) {
    if ((*(float*)((char*)proto + 0xe0)) <= 0.0f) return false;
    NxSphereShapeDesc* p = new NxSphereShapeDesc;
    if (((ShapeNameBuffer*)&proto->name8)->size > 0) {
        p->name = (char*)operator new(((ShapeNameBuffer*)&proto->name8)->size + 1);
        if (p->name) {
            ShapeNameBuffer tmp;
            ShapeNameBuffer* s = ((ShapeNameBuffer*)&proto->name8)->FUN_004C3AE0(&tmp);
            const char* src; if (s->cap >= 16) src = s->u.ptr; else src = (char*)s->u.buf;
            char* dst = (char*)p->name;
            char c; do { c = *src++; *dst++ = c; } while(c);
            if (tmp.cap >= 16) operator delete(tmp.u.ptr);
        }
    }
    p->radius = (*(float*)((char*)proto + 0xe0));
    Math::Matrix4x4f pose;
    p->localPose = ToNxMat34((float*)((proto->*reinterpret_cast<Math::Matrix4x4f* (ShapePrototype::*)(Math::Matrix4x4f*)>(&ShapePrototype::GetLocalPose))(&pose)));
    *out = p;
    return true;
}


