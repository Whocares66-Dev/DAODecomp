#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "Graphics/IRenderableNode.h"

// FUNCTION: 0x00546650
void GraphicsStructures::Object::SetEnvModelCutAwayOverride(bool override)
{
    unsigned int count = renderableNodes.size();
    for (unsigned int i = 0; i < count; ++i) {
        if (renderableNodes[i]->GetKind() == 1) {
            static_cast<ObjectNodeMesh*>(renderableNodes[i])->byte1C9 = override;
        }
    }
    if (override) {
        flags |= 8;
    } else {
        flags &= ~8u;
    }
}
