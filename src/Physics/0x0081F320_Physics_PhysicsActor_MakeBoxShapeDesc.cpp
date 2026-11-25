#include <xstring>
namespace std { template<> basic_string<char>::~basic_string(); }
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>

#include "Math/Vector3.h"
#include "Physics/ShapePrototype.h"
#include "Physics/PhysicsActor.h"

// the shape's name as ECString::ToNarrow 0x004C3AE0 returns it (a pool char string, viewed without a char array: the
// original has no /GS cookie here)
struct ShapeNameBuffer { int unk0; union { char* ptr; int buf[4]; } u; int size; unsigned cap; ShapeNameBuffer* FUN_004C3AE0(ShapeNameBuffer*); };
template<> void std::vector<NxShapeDesc*>::push_back(NxShapeDesc* const& value);  // out of line
namespace Physics {
NxVec3 ToNxVec3(const Vector3&);  // 0x00837A40
NxMat34 ToNxMat34(const float*);  // 0x00837AE0
}
// FUNCTION: 0x0081F320
bool Physics::PhysicsActor::MakeBoxShapeDesc(std::vector<NxShapeDesc*>* out, ShapePrototype* proto) {
    Vector3& dims = *(Vector3*)((char*)proto + 0xe0);
    if (!(dims.x <= 0.0f) && !(dims.y <= 0.0f) && !(dims.z <= 0.0f)) {
        NxBoxShapeDesc* p = new NxBoxShapeDesc;
        if (((ShapeNameBuffer*)&proto->name8)->size > 0) {
            p->name = (char*)operator new(((ShapeNameBuffer*)&proto->name8)->size + 1);
            if (p->name) {
                int storage[7];
                ShapeNameBuffer* tmp = (ShapeNameBuffer*)storage;
                ShapeNameBuffer* s = ((ShapeNameBuffer*)&proto->name8)->FUN_004C3AE0(tmp);
                const char* src; if (s->cap >= 16) src = s->u.ptr; else src = (char*)s->u.buf;
                char* dst = (char*)p->name;
                char c; do { c = *src++; *dst++ = c; } while(c);
                reinterpret_cast<std::string*>(tmp)->~basic_string();
            }
        }
        p->shapeFlags |= unk20 ? 7u : 0u;
        p->dimensions = ToNxVec3(dims);
        Math::Matrix4x4f pose;
        p->localPose = ToNxMat34((float*)((proto->*reinterpret_cast<Math::Matrix4x4f* (ShapePrototype::*)(Math::Matrix4x4f*)>(&ShapePrototype::GetLocalPose))(&pose)));
        out->push_back(p);
        return true;
    }
    return false;
}