#include "../../include/Renderer/ObjectNodeLightReference.h"

// From src/Rendering/0x00463280_Renderer_ObjectNodeLightReference_ObjectNodeLightReference.cpp
namespace Renderer {
// FUNCTION: 0x00463280
ObjectNodeLightReference::ObjectNodeLightReference(int p) {
    unk18 = p;
}
}

// From src/Rendering/0x004632B0_Renderer_ObjectNodeLightReference_ObjectNodeLightReference.cpp
namespace Renderer {
// FUNCTION: 0x004632B0
ObjectNodeLightReference::~ObjectNodeLightReference() {
    unk18 = 0;
}
}
