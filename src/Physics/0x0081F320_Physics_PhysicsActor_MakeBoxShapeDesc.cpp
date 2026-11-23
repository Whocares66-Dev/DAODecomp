#include <xstring>
namespace std { template<> basic_string<char>::~basic_string(); }
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include "Physics/ShapePrototype.h"
struct ShapeNameBuffer { int unk0; union { char* ptr; int buf[4]; } u; int size; unsigned cap;  ShapeNameBuffer* FUN_004C3AE0(ShapeNameBuffer*); };
namespace std {  template<class T> class vector { public: void push_back(const T&); }; }
struct Vec3 { float x,y,z; };
namespace Physics {
NxVec3 ToNxVec3(const Vec3&);
NxMat34 ToNxMat34(const float*);
class PhysicsActor { public: bool MakeBoxShapeDesc(std::vector<NxShapeDesc*>*, ShapePrototype*); char pad[0x20]; bool unk20; };
}
// FUNCTION: 0x0081F320
bool Physics::PhysicsActor::MakeBoxShapeDesc(std::vector<NxShapeDesc*>* out, ShapePrototype* proto) {
    Vec3& dims = *(Vec3*)((char*)proto + 0xe0);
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
