#include "GraphicsStructures/Object.h"
#include "Graphics/IRenderableNode.h"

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
