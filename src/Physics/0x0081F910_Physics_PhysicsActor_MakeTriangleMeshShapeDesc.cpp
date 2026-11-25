#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>

#include "Physics/MeshShapePrototype.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"

// the shape's name as ECString::ToNarrow 0x004C3AE0 returns it (a pool char string, viewed without a char array: the
// original has no /GS cookie here)
struct ShapeNameBuffer { int unk0; union { char* ptr; int buf[4]; } u; int size; unsigned cap; ShapeNameBuffer* FUN_004C3AE0(ShapeNameBuffer*); };
template<> void std::vector<NxTriangleMesh*>::push_back(NxTriangleMesh* const& value);  // out of line
template<> void std::vector<NxShapeDesc*>::push_back(NxShapeDesc* const& value);  // out of line
namespace Physics {
class PhysicsManager {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void Lock(int flag);
    virtual void Unlock();
    static PhysicsManager* Get();  // 0x00819550
    NxTriangleMesh* CreateTriangleMesh(MeshShapeData* data);
};
NxMat34* __cdecl ToNxMat34(void*, const float*);  // 0x00837AE0
}
// FUNCTION: 0x0081F910
void Physics::PhysicsActor::MakeTriangleMeshShapeDesc(std::vector<NxShapeDesc*>* out, ShapePrototype* proto) {
    PhysicsScene* owner = (PhysicsScene*)scene->nxScene->userData;
    __assume(owner != 0);
    Multithreading::Mutex* mutex = &owner->mutex;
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
    desc->localPose = *ToNxMat34(raw, (float*)((proto->*reinterpret_cast<Math::Matrix4x4f* (ShapePrototype::*)(Math::Matrix4x4f*)>(&ShapePrototype::GetLocalPose))(&pose)));
    desc->meshData = mesh;
    triangleMeshes.push_back(mesh);
    out->push_back((NxShapeDesc* const&)desc);
    PhysicsManager::Get()->Unlock();
    mutex->Unlock();
}