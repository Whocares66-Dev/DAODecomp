// Isolate the incidental Object declaration supplied by Dependency.h.
#define Object DependencyObjectHeaderView
#include "GraphicsStructures/Dependency.h"
#undef Object

namespace GraphicsStructures {

namespace Core {
template <class T>
class VectorBase {
public:
    void VectorRemoveValue(const T& value);
};
}

class Object {
public:
    void RemoveDependent(Dependency* dependency);
private:
    int pad0[0x264 / 4];
    Core::VectorBase<Dependency*> dependents;
};

}

// FUNCTION: 0x0054A2B0
void GraphicsStructures::Object::RemoveDependent(Dependency* dependency)
{
    typedef void (__thiscall *DetachedCallback)(Dependency*);
    // OnDetached is slot 0x20; this call site passes no stack argument.
    (*reinterpret_cast<DetachedCallback**>(dependency))[8](dependency);
    dependents.VectorRemoveValue(dependency);
}

