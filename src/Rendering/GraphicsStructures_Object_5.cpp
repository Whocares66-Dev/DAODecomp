#include "GraphicsStructures/Object.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNodeMesh.h"

// From src/Rendering/0x00545D90_GraphicsStructures_Object_FindRenderableNodeByName.cpp
// FUNCTION: 0x00545D90
Graphics::IRenderableNode* GraphicsStructures::Object::FindRenderableNodeByName(const ECBase::ECString* name)
{
    int count = (int)renderableNodes.size();
    for (int i = 0; i < count; ++i) {
        if (static_cast<ECBase::ECString*>(renderableNodes[i]->GetName())->EqualsNoCase(const_cast<ECBase::ECString*>(name)) == true) {
            return renderableNodes[i];
        }
    }
    return 0;
}

// From src/Rendering/0x00546650_GraphicsStructures_Object_SetEnvModelCutAwayOverride.cpp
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
