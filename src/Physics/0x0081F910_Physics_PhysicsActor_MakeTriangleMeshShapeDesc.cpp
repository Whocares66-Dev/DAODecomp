#include "Physics/ShapePrototype.h"  // verified class header (tools/adopt.py)
// The mesh header carries its own legacy base declarations. Isolate their
// names while retaining the published MeshShapePrototype layout.
#define ShapePrototype MeshHeaderShapePrototype
#include "Physics/MeshShapePrototype.h"
#undef ShapePrototype
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "../../Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Multithreading/Mutex.h"
struct ShapeNameBuffer { int unk0; union { char* ptr; int buf[4]; } u; int size; unsigned cap; ShapeNameBuffer* FUN_004C3AE0(ShapeNameBuffer*); };
namespace std {

template<class T> class vector { public: void push_back(const T&); };
}
namespace Physics {
class MeshShapeData;
class PhysicsManager { public: static PhysicsManager* Get(); virtual void Slot0(); virtual void Slot1(); virtual void Lock(int); virtual void Unlock(); NxTriangleMesh* CreateTriangleMesh(MeshShapeData*); };
NxMat34* __cdecl ToNxMat34(void*, const float*);
struct PhysicsScene { int pad; Multithreading::Mutex mutex; }; struct Holder24Ref { int pad; PhysicsScene* scene; }; struct Holder24 { char pad[0x24]; Holder24Ref* unk24; };
class PhysicsActor { public: int pad0[2]; Holder24* owner; char padC[0x14]; bool unk20; char pad21[0x5b]; std::vector<NxTriangleMesh*> meshes; void MakeTriangleMeshShapeDesc(std::vector<NxShapeDesc*>*, ShapePrototype*); };
}
// FUNCTION: 0x0081F910
void Physics::PhysicsActor::MakeTriangleMeshShapeDesc(std::vector<NxShapeDesc*>* out, ShapePrototype* proto) {
    PhysicsScene* scene = owner->unk24->scene;
    __assume(scene != 0);
    Multithreading::Mutex* mutex = &scene->mutex;
    mutex->Lock(-1);
    PhysicsManager::Get()->Lock(1);
    NxTriangleMeshShapeDesc* desc = new NxTriangleMeshShapeDesc;
    int raw[12];
    if (static_cast<int>(proto->name8.size()) > 0) {
        desc->name = (char*)operator new(static_cast<int>(proto->name8.size()) + 1);
        if (desc->name) {
            ShapeNameBuffer& tmp = *(ShapeNameBuffer*)raw;
            ShapeNameBuffer* s = ((ShapeNameBuffer*)&proto->name8)->FUN_004C3AE0(&tmp);
            const char* src = s->cap >= 16 ? s->u.ptr : (char*)s->u.buf;
            char* dst = (char*)desc->name;
            char c; do { c = *src++; *dst++ = c; } while(c);
            if (tmp.cap >= 16) operator delete(tmp.u.ptr);
        }
    }
    desc->shapeFlags |= unk20 ? 7 : 0;
    desc->meshFlags = ((MeshShapePrototype*)proto)->unk100 == 1;
    MeshShapeData* data = ((MeshShapePrototype*)proto)->GetMesh();
    NxTriangleMesh* mesh = PhysicsManager::Get()->CreateTriangleMesh(data);
    Math::Matrix4x4f pose;
    desc->localPose = *ToNxMat34(raw, (float*)(proto->*reinterpret_cast<Math::Matrix4x4f* (ShapePrototype::*)(Math::Matrix4x4f*)>(&ShapePrototype::GetLocalPose))(&pose));
    desc->meshData = mesh;
    meshes.push_back(mesh);
    out->push_back((NxShapeDesc* const&)desc);
    PhysicsManager::Get()->Unlock();
    mutex->Unlock();
}



