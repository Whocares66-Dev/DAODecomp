// Candidate for 0x00819F30 Physics::PhysicsParticleActor::AddTorque.

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace Physics {
class PhysicsManager {
public:
    static PhysicsManager* Get();
    virtual void vf0();
    virtual void vf4();
    virtual void Lock(int a);
    virtual void Unlock();
};

class PhysicsScene {
public:
    int pad0;
    Multithreading::Mutex lock;
};

class PhysicsActorProxy {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void v66(); virtual void v67(); virtual void v68(); virtual void v69();
    virtual void v70(); virtual void v71(); virtual void v72(); virtual void v73();
    virtual void AddTorqueNx(float* vec, int mode, int wake);
};

class IPhysicsActor {
public:
};

class PhysicsParticleActor : public Physics::IPhysicsActor {
public:
    virtual ~PhysicsParticleActor();
    virtual void GetMemoryFootprint(unsigned int* sizeOut, unsigned int* extraOut);
    void AddTorque(const float* v, int mode);
    PhysicsScene* unk4;
    PhysicsActorProxy* unk8;
};
}

namespace Physics {
float* __cdecl ToNxVec3(float* dst, const float* src);
int __cdecl ToNxEnum(int* mode);
}

// FUNCTION: 0x00819F30
void Physics::PhysicsParticleActor::AddTorque(const float* v, int mode)
{
    unk4->lock.Lock(-1);
    Physics::PhysicsManager* m = Physics::PhysicsManager::Get();
    m->Lock(1);
    float vec[3];
    Physics::ToNxVec3(vec, v);
    int e = Physics::ToNxEnum(&mode);
    unk8->AddTorqueNx(vec, e, 1);
    PhysicsScene* s = unk4;
    Physics::PhysicsManager* m2 = Physics::PhysicsManager::Get();
    m2->Unlock();
    s->lock.Unlock();
}
