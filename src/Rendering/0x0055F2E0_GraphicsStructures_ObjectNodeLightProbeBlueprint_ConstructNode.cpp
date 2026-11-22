#include <new>
#include "GraphicsStructures/ObjectNodeLightProbe.h"  // verified class header (tools/adopt.py)

namespace Graphics {

}

namespace Physics {

}

namespace FacialAnimation {

}

namespace Graphics {

}

namespace GraphicsStructures {

}

namespace GraphicsStructures {

}

namespace GraphicsStructures {

}

namespace GraphicsStructures {

}

namespace GraphicsStructures {
class ObjectNodeLightProbeBlueprint {
public:
    int unk0[0x144 / 4];
    int envMapNameSize;
    static void* __cdecl ConstructNode(void* memory, void* owner, void* blueprint);
};
}

// FUNCTION: 0x0055F2E0
void* __cdecl GraphicsStructures::ObjectNodeLightProbeBlueprint::ConstructNode(void* memory, void* owner, void* blueprint)
{
    return new (memory) GraphicsStructures::ObjectNodeLightProbe(owner, blueprint);
}
