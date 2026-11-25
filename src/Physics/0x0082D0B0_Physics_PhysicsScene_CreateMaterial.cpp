#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/PhysicsScene.h"
#include "Physics/MaterialPrototype.h"
#include "Multithreading/ScopedLock.h"
#include "Graphics/IMemoryFootprint.h"

// out of line in the exe
template<> void std::vector<NxMaterial*>::push_back(NxMaterial* const& value);
template<> unsigned int& std::map<ECBase::ECString, unsigned int>::operator[](const ECBase::ECString& key);
template<> Physics::MaterialPrototype*& stdext::hash_map<unsigned int, Physics::MaterialPrototype*, ECBase::ECHashParams<unsigned int> >::operator[](const unsigned int& key);

namespace Physics {
// No PhysicsManager header yet (vftable 0x00B26A4C: slots 2/3 Lock 0x00818680 / Unlock 0x008186B0); the prefix this
// file calls
class PhysicsManager : public Graphics::IMemoryFootprint {
public:
    virtual bool Lock(bool wait);
    virtual void Unlock();
    static PhysicsManager* Get();  // 0x00819550
};
int __cdecl ToNxEnum(int* mode);  // 0x00837690
NxVec3 __cdecl ToNxVec3(const float* src);  // 0x00837A40
}

// FUNCTION: 0x0082D0B0
unsigned int Physics::PhysicsScene::CreateMaterial(MaterialPrototype* param)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    MaterialPrototype* __restrict prototype = param;
    ECBase::ECString* name = &prototype->name;
    if (name->EqualsNoCase(L"BADNAME")) {
        return 0;
    }
    NxMaterialDesc desc;
    desc.dynamicFriction = prototype->unk0;
    desc.staticFriction = prototype->unk4;
    desc.restitution = prototype->unk8;
    desc.dynamicFrictionV = prototype->unkC;
    desc.staticFrictionV = prototype->unk10;
    desc.dirOfAnisotropy = ToNxVec3(&prototype->unk20);
    desc.flags = prototype->IsAnisotropic();
    desc.frictionCombineMode = (NxCombineMode)ToNxEnum((int*)&prototype->unk34);
    desc.restitutionCombineMode = (NxCombineMode)ToNxEnum((int*)&prototype->unk38);
    mutex.Lock(-1);
    Physics::PhysicsManager::Get()->Lock(true);
    NxMaterial* obj = nxScene->createMaterial(desc);
    param = (MaterialPrototype*)obj;
    Physics::PhysicsManager::Get()->Unlock();
    mutex.Unlock();
    materials.push_back((NxMaterial*&)param);
    unsigned int& key = (unsigned int&)param;
    key = obj->getMaterialIndex();
    unsigned int id = (unsigned short)key;
    key = id;
    prototypesByIndex[key] = prototype;
    materialNames.map[*name] = id;
    return id;
}
