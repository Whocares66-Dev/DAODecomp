#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNode.h"

// FUNCTION: 0x005B0EE0
float* Graphics::IRenderableNode::GetModelWorldMatrix()
{
    GraphicsStructures::ObjectNode* node = reinterpret_cast<GraphicsStructures::ObjectNode*>(reinterpret_cast<char*>(this) - 0x180);
    return reinterpret_cast<float*>(&node->unk20);
}
