#include "GraphicsStructures/ObjectNode.h"

namespace GraphicsStructures {

// FUNCTION: 0x005426C0
void* __fastcall FindSimulatableNodeByName(Object* object, void*, const ECBase::ECString* name)
{
    // The Object header still covers the root node at +0x4c with padding.
    ObjectNode* rootNode = *reinterpret_cast<ObjectNode* const*>(&object->pad30[7]);
    if (rootNode != 0) {
        return rootNode->FindSimulatableNodeByName(name);
    }
    return 0;
}

}
