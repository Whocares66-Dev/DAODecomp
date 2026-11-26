#include <new>

namespace GraphicsStructures {
class ObjectNodeCloth {
public:
    ObjectNodeCloth(void* owner, void* blueprint);
};
}

// FUNCTION: 0x005B3650
void* __cdecl CreateObjectNodeCloth(void* memory, void* a, void* b)
{
    return new (memory) GraphicsStructures::ObjectNodeCloth(a, b);
}
