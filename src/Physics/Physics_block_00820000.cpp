#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)

class ActorRef;

class NxShape {
public:
    virtual void vf00();
    virtual ActorRef* vf04();
};

namespace Physics {
unsigned int __cdecl GetActorObjectId(ActorRef* p);
namespace PhysicsScene {
class PhysicsEntityReport {
public:
    unsigned int GetObjectId(NxShape* shape);
};
}
}

namespace Physics {
bool __stdcall GroupsMaskEquals(void* a, void* b);
}

class NxUserRaycastReport {
public:
    virtual void onHit() = 0;
    virtual void vf04();
};

struct V3 {
    float x, y, z;
    V3& operator=(const V3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct Ray6 {
    V3 a, b;
};

namespace Physics {
class RaycastReportAll : public NxUserRaycastReport {
public:
    RaycastReportAll(int a, float b, int c, int d, const Ray6* e, bool f);
    virtual void onHit();
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    float unk14;
    Ray6 r;
    bool unk30;
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

class NxMat34;

namespace Physics {
template<class T> class PhysicsNxActorVariableSet {
public:
    virtual ~PhysicsNxActorVariableSet();
};
}

namespace Core {
class Core {
public:
    template<class T> int VectorIndexOf(T* value);
};
}

namespace ECBase {
template<class T> struct ECDynArray : public Core::Core {
    int unk0;
    T* first;
    T* last;
    T* end;
    static T s_default;

    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return first[n];
    }
    T* At(unsigned int index) {
        if (index < size()) {
            return &(*this)[index];
        }
        return &s_default;
    }
};
}

namespace Multithreading {



}

namespace Physics {
template<class T> class VariableSetPool {
public:
    typedef PhysicsNxActorVariableSet<NxMat34>* Elem;
    char pad0[0x10];
    ECBase::ECDynArray<Elem> unk10;
    unsigned int unk20;
    Multithreading::Mutex mutex24;

    void Release(void** slot);
};

// From src/Physics/0x00820FC0_Physics_PhysicsScene_PhysicsEntityReport_GetObjectId.cpp
// FUNCTION: 0x00820FC0
unsigned int Physics::PhysicsScene::PhysicsEntityReport::GetObjectId(NxShape* shape)
{
    return Physics::GetActorObjectId(shape->vf04());
}

// From src/Physics/0x00821520_Physics_GroupsMaskEquals.cpp
// FUNCTION: 0x00821520
bool __stdcall Physics::GroupsMaskEquals(void* a, void* b)
{
    int* pa = (int*)a;
    int* pb = (int*)b;
    if (pa[0] == pb[0] && pa[1] == pb[1] && pa[2] == pb[2] && pa[3] == pb[3]) {
        return true;
    }
    return false;
}

// From src/Physics/0x00822070_Physics_RaycastReportAll_RaycastReportAll.cpp
// FUNCTION: 0x00822070
Physics::RaycastReportAll::RaycastReportAll(int a, float b, int c, int d, const Ray6* e, bool f)
{
    unk14 = b;
    unk4 = a;
    unk8 = c;
    unkC = d;
    unk10 = 0;
    r.a = e->a;
    r.b = e->b;
    unk30 = f;
}

// From src/Physics/0x00823460_Physics_VariableSetPool_Release.cpp
// FUNCTION: 0x00823460
template<> void VariableSetPool<PhysicsNxActorVariableSet<NxMat34> >::Release(void** slot)
{
    unsigned int idx;
    Multithreading::ScopedLock lock(&mutex24, false);
    lock.Lock(-1);
    idx = unk10.VectorIndexOf((unsigned int*)slot);
    if (idx == 0xffffffff)
        return;
    if (idx >= unk20)
        return;
    ((Elem)*slot)->~PhysicsNxActorVariableSet<NxMat34>();
    unk20 = unk20 - 1;
    *unk10.At(idx) = *unk10.At(unk20);
    *unk10.At(unk20) = (Elem)*slot;
    *slot = 0;
}
}
