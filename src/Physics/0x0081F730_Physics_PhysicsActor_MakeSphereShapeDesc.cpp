#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
namespace Math { struct __declspec(align(16)) Matrix4x4f { float m[16]; }; }
namespace std { struct string { int unk0; union { char* ptr; int buf[4]; } u; int size; unsigned cap; string* FUN_004C3AE0(string*); }; template<class T> class vector { public: void push_back(const T&); }; }
namespace Physics {
class ShapePrototype { public: int pad0[2]; std::string name; char pad24[0xbc]; float radius; Math::Matrix4x4f* GetLocalPose(Math::Matrix4x4f*); };
NxMat34 __cdecl ToNxMat34(const float*);
class PhysicsActor { public: int pad0[8]; bool flag20; bool MakeSphereShapeDesc(std::vector<NxShapeDesc*>*, ShapePrototype*); };
}
// FUNCTION: 0x0081F730
bool Physics::PhysicsActor::MakeSphereShapeDesc(std::vector<NxShapeDesc*>* out, ShapePrototype* proto) {
    if (proto->radius <= 0.0f) return false;
    NxSphereShapeDesc* p = new NxSphereShapeDesc;
    if (proto->name.size > 0) {
        p->name = (char*)operator new(proto->name.size + 1);
        if (p->name) {
            std::string tmp;
            std::string* s = proto->name.FUN_004C3AE0(&tmp);
            const char* src; if (s->cap >= 16) src = s->u.ptr; else src = (char*)s->u.buf;
            char* dst = (char*)p->name;
            char c; do { c = *src++; *dst++ = c; } while(c);
            if (tmp.cap >= 16) operator delete(tmp.u.ptr);
        }
    }
    p->radius = proto->radius;
    Math::Matrix4x4f pose;
    p->localPose = ToNxMat34(proto->GetLocalPose(&pose)->m);
    p->shapeFlags |= flag20 ? 7 : 0;
    out->push_back((NxShapeDesc*)p);
    return true;
}
