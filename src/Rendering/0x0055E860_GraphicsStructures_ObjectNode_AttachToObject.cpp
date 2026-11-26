#include "GraphicsStructures/ObjectNode.h"

// FUNCTION: 0x0055E860
void GraphicsStructures::ObjectNode::AttachToObject()
{
    blueprint->AttachToObject(owner, this);
    for (unsigned int i = 0; i < children.InlineSize(); ++i) {
        children[i]->AttachToObject();
    }
}
