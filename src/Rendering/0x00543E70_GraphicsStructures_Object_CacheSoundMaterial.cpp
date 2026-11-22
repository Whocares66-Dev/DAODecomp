#include "GraphicsStructures/ObjectNode.h"

namespace GraphicsStructures {

static inline ObjectNode* GetRoot(ObjectNode* node)
{
    while (node->parent)
        node = node->parent;
    return node;
}

// FUNCTION: 0x00543E70
void __fastcall CacheSoundMaterial(Object* object)
{
    unsigned char material = 0;
    char* storage = reinterpret_cast<char*>(object);
    ObjectNode* node = *reinterpret_cast<ObjectNode**>(storage + 0x58);
    if (node != 0) {
        node = GetRoot(node);
        if (node->blueprint != 0)
            material = reinterpret_cast<const unsigned char*>(node->blueprint)[0x108];
        *reinterpret_cast<int*>(storage + 0x2F0) = material;
    }
}

}

