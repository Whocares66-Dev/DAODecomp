#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
namespace Math { struct __declspec(align(16)) Matrix4x4f { float m[16]; }; }
#include <string.h>
void* operator_new(unsigned int);
namespace std {
struct string { int unk0; char* ptr; int unk8[3]; int size; unsigned cap; ~string(); };
struct wstring { std::string* FUN_004C3AE0(void*); int pad0[7]; };
template<class T> struct vector { void push_back(const T&); };
}

namespace Physics {
class ShapePrototype { public: int pad0[2]; std::wstring name8; char pad24[0xbc]; float radius, height; Math::Matrix4x4f* GetLocalPose(Math::Matrix4x4f*); };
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


            std::string* s = proto->name8.FUN_004C3AE0(raw);
            const char* src;
            if (s->cap >= 16) src = s->ptr; else src = (char*)&s->ptr;
            char* dst = (char*)desc->name;
            while (true) { char c = *src; *dst = c; ++src; ++dst; if (!c) break; }
            ((std::string*)raw)->~string();
        }
    }
    desc->radius = *(float*)((char*)proto + 0xe0);
    desc->height = *(float*)((char*)proto + 0xe4);
    desc->localPose = *ToNxMat34(raw, (float*)proto->GetLocalPose(&pose));
    desc->shapeFlags |= unk20 ? 7 : 0;
    out->push_back((NxShapeDesc* const&)desc);
    return true;
    }
    }
    return false;
}









