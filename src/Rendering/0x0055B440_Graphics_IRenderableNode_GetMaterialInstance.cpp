#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNode.h"

// FUNCTION: 0x0055B440
void* Graphics::IRenderableNode::GetMaterialInstance()
{
    GraphicsStructures::ObjectNode* node = reinterpret_cast<GraphicsStructures::ObjectNode*>(reinterpret_cast<char*>(this) - 0x180);
    return node->materialInstance;
}
