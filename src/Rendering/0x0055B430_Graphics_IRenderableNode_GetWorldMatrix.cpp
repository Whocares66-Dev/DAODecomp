#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNode.h"

// FUNCTION: 0x0055B430
float* Graphics::IRenderableNode::GetWorldMatrix()
{
    GraphicsStructures::ObjectNode* node = reinterpret_cast<GraphicsStructures::ObjectNode*>(reinterpret_cast<char*>(this) - 0x180);
    return reinterpret_cast<float*>(&node->worldMatrix);
}
