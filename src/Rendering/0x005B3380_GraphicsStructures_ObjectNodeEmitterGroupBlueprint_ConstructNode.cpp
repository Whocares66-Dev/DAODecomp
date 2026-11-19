#include <new>

namespace GraphicsStructures {
class ObjectNodeEmitterGroup {
public:
    ObjectNodeEmitterGroup(void* a, void* b);
    char pad0[0x0];
};

class ObjectNodeEmitterGroupBlueprint {
public:
    static void* ConstructNode(void* memory, void* a, void* b);
};
}

// FUNCTION: 0x005B3380
void* __cdecl GraphicsStructures::ObjectNodeEmitterGroupBlueprint::ConstructNode(void* memory, void* a, void* b)
{
    return new (memory) ObjectNodeEmitterGroup(a, b);
}
