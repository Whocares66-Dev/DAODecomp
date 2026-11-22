#include "GraphicsStructures/ObjectNode.h"

namespace GraphicsStructures {
// The Object declaration has padding over the root node at offset 0x58.
// Keep the member-call ABI with the object in ECX and the name on the stack.
// FUNCTION: 0x005426A0
ObjectNode* __fastcall FindNodeByName(Object* object, void*, const ECBase::ECString* name)
{
    ObjectNode* rootNode = reinterpret_cast<ObjectNode*>(object->pad30[(0x58 - 0x30) / 4]);
    if (rootNode != 0)
        return rootNode->FindNodeByName(name);
    return 0;
}
}
