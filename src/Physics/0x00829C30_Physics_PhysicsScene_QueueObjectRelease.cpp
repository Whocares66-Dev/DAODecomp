#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "../../Foundation/include/NxMat34.h")
#include <NxPhysics.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x00829C30 Physics::PhysicsScene::QueueObjectRelease.

namespace std {
template<class T>
class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    struct iterator { vector* owner; T* pos; };
    void insert(iterator* out, vector* self, T* where, const T* value);

};
}

namespace Physics {
void __cdecl DestroyActorUserRecord(NxActor* actor);
void __cdecl DestroyShapeUserRecord(NxShape* shape);
}

namespace Physics {
class PhysicsActor {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual NxActor* GetNxActor(unsigned int index);
    virtual void ReleaseOwner();
    virtual void RemoveFromScene();
};

class PhysicsScene {
public:
    virtual ~PhysicsScene();
    Multithreading::Mutex mutex;
    char pad24[0x114 - 0x24];
    std::vector<unsigned int> queue;
    void QueueObjectRelease(PhysicsActor* volatile object);
};

// FUNCTION: 0x00829C30
void PhysicsScene::QueueObjectRelease(PhysicsActor* volatile object)
{
    union { PhysicsScene* scene; std::vector<unsigned int>::iterator outIt; } state;
    PhysicsScene* scene = this;
    state.scene = scene;
    _ReadWriteBarrier();
    NxShape* const* shapes = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    PhysicsActor* obj = (PhysicsActor*)object;
    unsigned int i = 0;
    if (obj->GetNxActor(0) != 0) {
        do {
            NxActor* actor = obj->GetNxActor(i);
            unsigned int count = actor->getNbShapes();
            shapes = actor->getShapes();
            for (unsigned int k = 0; k < count; ++k) {
                DestroyShapeUserRecord(shapes[k]);
            }
            DestroyActorUserRecord(actor);
            ++i;
        } while (obj->GetNxActor(i) != 0);
        scene = state.scene;
    }
    obj->ReleaseOwner();
    obj->RemoveFromScene();
    std::vector<unsigned int>* q = &scene->queue;
    unsigned int n = q->first == 0 ? 0 : (unsigned int)(q->last - q->first);
    unsigned int cap = q->first == 0 ? 0 : (unsigned int)(q->end - q->first);
    if (n < cap) {
        unsigned int* dest = q->last;
        *dest++ = (unsigned int)obj;
        q->last = dest;
    } else {
        unsigned int* where = q->last;
        if (q->first > where) _invalid_parameter_noinfo();
        q->insert(&state.outIt, q, where, (const unsigned int*)&object);
    }
}
}
