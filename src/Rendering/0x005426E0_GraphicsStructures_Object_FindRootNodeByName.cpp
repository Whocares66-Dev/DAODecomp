#include "GraphicsStructures/ObjectNode.h"

namespace GraphicsStructures {
// FUNCTION: 0x005426E0
ObjectNode* __fastcall FindRootNodeByName(Object* object, void*, const ECBase::ECString* name)
{
    // The root node occupies offset 0x58 in Object's partially identified layout.
    ObjectNode* rootNode = reinterpret_cast<ObjectNode*>(object->pad30[(0x58 - 0x30) / 4]);
    if (rootNode != 0) {
        return rootNode->FindNodeByName(name);
    }
    return 0;
}
}
