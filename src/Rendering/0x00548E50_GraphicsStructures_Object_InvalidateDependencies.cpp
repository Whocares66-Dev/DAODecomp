// Isolate the incidental Object declaration supplied by Dependency.h.
#define Object DependencyObjectHeaderView
#include "GraphicsStructures/Dependency.h"
#undef Object

namespace ECBase {
template<class T> class ECDynArray {
public:
    void GetVectorRange(T** begin, T** end);
private:
    T* first;
    T* last;
    int unkTail[2];
};
}

namespace GraphicsStructures {
class Object {
public:
    void InvalidateDependencies();
private:
    char pad0[0xED];
    bool transformsPending;
    char pad1[0x1F8 - 0xEE];
    ECBase::ECDynArray<Dependency*> dependencies;
    char pad2[0x264 - 0x208];
    ECBase::ECDynArray<Dependency*> dependents;
};
}

// FUNCTION: 0x00548E50
void GraphicsStructures::Object::InvalidateDependencies()
{
    transformsPending = true;
    GraphicsStructures::Dependency** end;
    GraphicsStructures::Dependency** begin;
    dependencies.GetVectorRange(&begin, &end);
    GraphicsStructures::Dependency** it = begin;
    GraphicsStructures::Dependency** e = end;
    if (it != e) {
        do {
            (*it)->appliedThisFrame = false;
            ++it;
        } while (it != e);
        begin = it;
    }
    dependents.GetVectorRange(&begin, &end);
    it = begin;
    e = end;
    if (it != e) {
        do {
            (*it)->appliedThisFrame = false;
            ++it;
        } while (it != e);
    }
}

