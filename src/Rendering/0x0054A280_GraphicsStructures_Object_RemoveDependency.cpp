namespace ECBase {
template <class T>
class ECDynArray {
public:
    void* data;
    int count;
    int capacity;
    int pad;
    void VectorRemoveValue(T* value);
};
}

// The shared Object declaration ends before its dependency array.
#define vf88(argument) vf88(argument); void RemoveDependency(void* dependency); private: char pad0[0x1f8 - sizeof(void*)]; ECBase::ECDynArray<void*> dependencies
// The detach call at 0x0054A280 uses the zero-argument slot 0x20 ABI.
#define OnDetached(argument) OnDetached()
#include "GraphicsStructures/Dependency.h"
#undef OnDetached
#undef vf88

// FUNCTION: 0x0054A280
void GraphicsStructures::Object::RemoveDependency(void* dependency)
{
    static_cast<GraphicsStructures::Dependency*>(dependency)->OnDetached();
    dependencies.VectorRemoveValue(&dependency);
}
