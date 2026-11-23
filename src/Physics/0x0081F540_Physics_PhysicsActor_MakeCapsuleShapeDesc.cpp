#include <xstring>
namespace std { template<> basic_string<char>::~basic_string(); }
#include "Physics/ShapePrototype.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "../../Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include <string.h>
void* operator_new(unsigned int);
struct ShapeNameBuffer { int unk0; char* ptr; int unk8[3]; int size; unsigned cap;  ShapeNameBuffer* FUN_004C3AE0(void*); };
namespace std {

template<class T> struct vector { void push_back(const T&); };
}

namespace Physics {
NxMat34* __cdecl ToNxMat34(void*, const float*);
class PhysicsActor { public: char pad0[0x20]; bool unk20; bool MakeCapsuleShapeDesc(std::vector<NxShapeDesc*>*, ShapePrototype*); };
}
// FUNCTION: 0x0081F540
bool Physics::PhysicsActor::MakeCapsuleShapeDesc(std::vector<NxShapeDesc*>* out, ShapePrototype* proto)
{
    if (!(*(float*)((char*)proto + 0xe0) <= 0.0f)) {
    if (!(*(float*)((char*)proto + 0xe4) <= 0.0f)) {
    NxCapsuleShapeDesc* desc = new NxCapsuleShapeDesc;
    Math::Matrix4x4f pose;
    int raw[12];
    int len = *(int*)((char*)proto + 0x1c);
    if (len > 0) {
        desc->name = (char*)operator_new(len + 1);
        if (desc->name) {


            ShapeNameBuffer* s = ((ShapeNameBuffer*)&proto->name8)->FUN_004C3AE0(raw);
            const char* src;
            if (s->cap >= 16) src = s->ptr; else src = (char*)&s->ptr;
            char* dst = (char*)desc->name;
            while (true) { char c = *src; *dst = c; ++src; ++dst; if (!c) break; }
            reinterpret_cast<std::string*>(raw)->~basic_string();
        }
    }
    desc->radius = *(float*)((char*)proto + 0xe0);
    desc->height = *(float*)((char*)proto + 0xe4);
    desc->localPose = *ToNxMat34(raw, (float*)(proto->*reinterpret_cast<Math::Matrix4x4f* (ShapePrototype::*)(Math::Matrix4x4f*)>(&ShapePrototype::GetLocalPose))(&pose));
    desc->shapeFlags |= unk20 ? 7 : 0;
    out->push_back((NxShapeDesc* const&)desc);
    return true;
    }
    }
    return false;
}









