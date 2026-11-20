#include <windows.h>

class NxShape {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(int mode);
    virtual void* vf74();
};

class NxActor {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08();
    virtual void vf0C(int mode);
    virtual void* vf10();
    virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48();
    virtual unsigned int vf4C();
    virtual NxShape** vf50();
};

class ActorSink {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(NxActor* actor);
};

class Holder {
public:
    int pad[9];
    ActorSink* sink;
};

extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end_;
    static T s_default;
    void RemoveAt(unsigned int index);
    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& at(unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return *(first + i);
    }
    __forceinline T& operator[](unsigned int i) {
        if (i < size())
            return at(i);
        return s_default;
    }
};
}

void __cdecl operator_delete(void* p);
namespace Physics {
void __cdecl DestroyActorUserRecord(void* actor);
void __cdecl DestroyShapeUserRecord(void* shape);
class PhysicsActor {
public:
    void ReleaseNxActorAt(unsigned int index);
    __forceinline void DestroyOne(NxActor* actor) {
        if (*(int*)((char*)actor + 4) != 0) {
            DestroyActorUserRecord(actor);
            *(int*)((char*)actor + 4) = 0;
        }
        unsigned int count = actor->vf4C();
        NxShape** shapes = actor->vf50();
        for (unsigned int i = 0; i < count; i++) {
            DestroyShapeUserRecord(shapes[i]);
        }
        for (unsigned int j = 0; j < count; j++) {
            void* mem = shapes[j]->vf74();
            shapes[j]->vf70(0);
            operator_delete(mem);
        }
        void* p = actor->vf10();
        actor->vf0C(0);
        operator_delete(p);
    }
private:
    int pad0[2];
public:
    Holder* unk8;
    ECBase::ECDynArray<NxActor*> actors;
};
}

// FUNCTION: 0x0081EAA0
void Physics::PhysicsActor::ReleaseNxActorAt(unsigned int index) {
    NxActor* actor = actors[index];
    if (actor != 0) {
        DestroyOne(actor);
        Holder* h = unk8;
        if (h != 0) {
            h->sink->vf20(actor);
        }
        actors.RemoveAt(index);
    }
}
