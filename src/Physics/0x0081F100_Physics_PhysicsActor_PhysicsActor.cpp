#ifndef WIN32
#define WIN32
#endif
#define NxMat34 DAO_NxMat34_header_collision
#include <NxMat34.h>
#undef NxMat34
#include <NxPhysics.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int pad;
    T* first;
    T* last;
    T* end;
public:
    void _Tidy() throw();
    void VectorClear(bool clear);
    unsigned int Count() const { return first == 0 ? 0 : last - first; }
    bool Empty() const { return Count() == 0; }
    T& ElementAt(unsigned i) { if (!(i < Count())) _invalid_parameter_noinfo(); return first[i]; }
    T& At(unsigned i, T& fallback) { if (i < Count()) return ElementAt(i); return fallback; }
    ~vector() throw() { _Tidy(); }
};
class wstring {
    int pad[7];
public:
    ~wstring();
};
}

namespace ECBase { template<class T> class ECDynArray : public std::vector<T> { public: void Clear(bool); }; }

#include "Graphics/IMemoryFootprint.h"
inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

namespace Physics {

class PhysicsScene {
public:
    char pad0[0x24];
    NxScene* nxScene;
    void RemoveDynamicActor(void* actor);
    NxScene* GetNxScene() { return nxScene; }
};

class PhysicsActor : public Graphics::IMemoryFootprint {
public:
    virtual ~PhysicsActor();
    virtual void GetMemoryFootprint(int*, int*);
    void ReleaseOwner();
    void RemoveFromScene();
    void ReleaseNxActorAt(unsigned int index);
    Graphics::IMemoryFootprint* memoryFootprint;
    PhysicsScene* scene;
    std::vector<NxActor*> actorsA;
    Graphics::IMemoryFootprint* memoryOwner;
    int pad20;
    std::wstring name;
    int unk40;
    int pad44[2];
    std::vector<NxShape*> v4c;
    std::vector<NxShape*> v5c;
    std::vector<NxConvexMesh*> v6c;
    std::vector<NxTriangleMesh*> v7c;
    std::vector<void*> v8c;
    std::vector<void*> v9c;
    std::vector<void*> vac;
    std::vector<void*> vbc;
};

}

extern NxConvexMesh* DAT_00c398a8;
extern NxTriangleMesh* DAT_00c398ac;

// FUNCTION: 0x0081F100
Physics::PhysicsActor::~PhysicsActor()
{
    ReleaseOwner();
    RemoveFromScene();
    if (scene->GetNxScene() && !actorsA.Empty()) {
        while (!actorsA.Empty()) ReleaseNxActorAt(actorsA.Count() - 1);
        std::vector<NxConvexMesh*>* pv = &v6c;
        int count = (pv->first == 0) ? 0 : pv->Count();
        for (unsigned int i = 0; i < (unsigned int)count; ++i) {
            NxPhysicsSDK& o = scene->nxScene->getPhysicsSDK();
            NxConvexMesh** p = &pv->At(i, DAT_00c398a8);
            o.releaseConvexMesh(**p);
        }
        ((ECBase::ECDynArray<NxConvexMesh*>*)pv)->Clear(false);

        std::vector<NxTriangleMesh*>* pv2 = &v7c;
        count = (pv2->first == 0) ? 0 : pv2->Count();
        for (unsigned int j = 0; j < (unsigned int)count; ++j) {
            NxPhysicsSDK& o = scene->nxScene->getPhysicsSDK();
            NxTriangleMesh** p = &pv2->At(j, DAT_00c398ac);
            o.releaseTriangleMesh(**p);
        }
        ((ECBase::ECDynArray<NxTriangleMesh*>*)pv2)->Clear(false);
    }
    if (unk40 == 0)
        scene->RemoveDynamicActor(this);
}
