#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace std {
template<class T> class vector {
public:
    int pad[4];
    void push_back(const T& v);
};
}

class Core {
public:
    void VectorClear(int clear);
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    unsigned int Size() const { return first == 0 ? 0 : last - first; }
    T& at(unsigned int i) {
        if (!(i < Size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    T& operator[](unsigned int i) {
        if (i < Size())
            return at(i);
        return s_default;
    }
};
}

namespace Physics {

class IMemoryFootprint {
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
    virtual void* GetNxActor(void* out);
};

class PhysicsManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void Lock(int flag);
    virtual void Unlock();
    static PhysicsManager* Get();
};

class PhysicsActor;

class LinkedObjectPrototype {
public:
    virtual void vf00();
    virtual unsigned int Create(PhysicsActor* actor, unsigned int h);
};

class PhysicsScene {
public:
    int pad0;
    Multithreading::Mutex mutex;
};

class Holder24Ref {
public:
    int pad0;
    PhysicsScene* scene;
};

class Holder24 {
public:
    int pad0[9];
    Holder24Ref* unk24;
};

class PhysicsActor {
public:
    virtual ~PhysicsActor();
    virtual void GetMemoryFootprint(int* size, int* extra) const;
    void CreateLinkedObjects();

    IMemoryFootprint* memoryFootprint;
    Holder24* owner;
    int pad0C[0x24];
    ECBase::ECDynArray<LinkedObjectPrototype*> linkedObjects;
    int padA8[5];
    std::vector<unsigned int> linkedObjectIds;
};

}

// FUNCTION: 0x0081FF00
void Physics::PhysicsActor::CreateLinkedObjects()
{
    PhysicsScene* scene = owner->unk24->scene;
    scene->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(1);

    unsigned int count = linkedObjects.Size();
    for (unsigned int i = 0; i < count; i++) {
        unsigned int h = (unsigned int)memoryFootprint->GetNxActor((char*)linkedObjects[i] + 8);
        unsigned int id = linkedObjects[i]->Create(this, h);
        if (id != 0)
            linkedObjectIds.push_back(id);
    }
    ((Core*)&linkedObjects)->VectorClear(0);
    PhysicsManager::Get()->Unlock();
    scene->mutex.Unlock();
}
