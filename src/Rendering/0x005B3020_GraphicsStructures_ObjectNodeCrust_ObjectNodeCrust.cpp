#include <new>

namespace GraphicsStructures {
class ObjectNodeCrust {
public:
    ObjectNodeCrust(void* owner, void* blueprint);
};
}

// FUNCTION: 0x005B3020
void* __cdecl CreateObjectNodeCrust(void* memory, void* a, void* b)
{
    return new (memory) GraphicsStructures::ObjectNodeCrust(a, b);
}
