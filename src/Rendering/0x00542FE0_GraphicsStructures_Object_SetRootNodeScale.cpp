#include "GraphicsStructures/ObjectNode.h"

namespace GraphicsStructures {
// The IBaseObject receiver is eight bytes into Object.
// FUNCTION: 0x00542FE0
void __fastcall SetRootNodeScale(char* baseObject, void*, const void* scale)
{
    Object* object = reinterpret_cast<Object*>(baseObject - 8);
    ObjectNode* rootNode = reinterpret_cast<ObjectNode*>(object->pad30[(0x58 - 0x30) / 4]);
    if (rootNode != 0) {
        object->unkEC = true;
        object->unkED = true;
        *reinterpret_cast<__m128*>(&rootNode->localScale) = *static_cast<const __m128*>(scale);
    }
}
}
