#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include "Physics/ShapePrototype.h"
namespace std { struct string { int unk0; union { char* ptr; int buf[4]; } u; int size; unsigned cap; ~string(); string* FUN_004C3AE0(string*); }; }
struct Vec3 { float x,y,z; };
namespace Physics {
NxVec3 ToNxVec3(const Vec3&);
NxMat34 ToNxMat34(const float*);
class PhysicsParticleActor { public: static bool __stdcall MakeBoxShapeDesc(NxShapeDesc**, ShapePrototype*); };
}
// FUNCTION: 0x0081A880
bool __stdcall Physics::PhysicsParticleActor::MakeBoxShapeDesc(NxShapeDesc** out, ShapePrototype* proto) {
    Vec3& dims = *(Vec3*)((char*)proto + 0xe0);
    if (!(dims.x <= 0.0f) && !(dims.y <= 0.0f) && !(dims.z <= 0.0f)) {
        NxBoxShapeDesc* p = new NxBoxShapeDesc;

        if (((std::string*)&proto->name8)->size > 0) {
            p->name = (char*)operator new(((std::string*)&proto->name8)->size + 1);
            if (p->name) {
                int storage[7];
                std::string* tmp = (std::string*)storage;
                std::string* s = ((std::string*)&proto->name8)->FUN_004C3AE0(tmp);
                const char* src; if (s->cap >= 16) src = s->u.ptr; else src = (char*)s->u.buf;
                char* dst = (char*)p->name;
                char c; do { c = *src++; *dst++ = c; } while(c);
                tmp->~string();
            }
        }
        p->dimensions = ToNxVec3(dims);
        Math::Matrix4x4f pose;
        p->localPose = ToNxMat34((float*)((proto->*reinterpret_cast<Math::Matrix4x4f* (ShapePrototype::*)(Math::Matrix4x4f*)>(&ShapePrototype::GetLocalPose))(&pose)));
        *out = p;
        return true;
    }
    return false;
}



