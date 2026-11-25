#include "GraphicsStructures/Object.h"

// FUNCTION: 0x0054D790
void GraphicsStructures::Object::AddRenderableNode(Graphics::IRenderableNode* node)
{
    if (renderableNodes.IndexOf(node) == -1)
        renderableNodes.push_back(node);
}
