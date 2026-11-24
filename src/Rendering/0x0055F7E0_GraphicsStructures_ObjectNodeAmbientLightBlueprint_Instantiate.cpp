#include "GraphicsStructures/ObjectNode.h"

namespace GraphicsStructures {



class ObjectNodeAmbientLightBlueprint : public ObjectNodeBlueprint {
public:
    virtual ObjectNode* Instantiate(char** cursor, void* aux, Object* owner, Object* crustTarget, ObjectBlueprint* objectBlueprint, int* arg6);
    static void* ConstructNode(void* memory, void* owner, void* blueprint);

    struct Color { float x, y, z, w; } color;
};

// Bind the member call omitted from the shared Object declaration to its VC8 symbol.
namespace calls {
namespace Object {
void AddLightNode();
typedef void (__thiscall* AddLightNodeFn)(GraphicsStructures::Object*, void*);
}
}

#pragma comment(linker, "/alternatename:?AddLightNode@Object@calls@GraphicsStructures@@YAXXZ=?AddLightNode@Object@GraphicsStructures@@QAEXPAX@Z")

}

// FUNCTION: 0x0055F7E0
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeAmbientLightBlueprint::Instantiate(char** cursor, void* aux, Object* owner, Object* crustTarget, ObjectBlueprint* objectBlueprint, int* arg6)
{
    ObjectNode* node = static_cast<ObjectNode*>(ConstructNode(*cursor, owner, this));
    *cursor = static_cast<char*>(*cursor) + 0x1b0;
    *reinterpret_cast<Color*>(reinterpret_cast<char*>(node) + 0x1a0) = color;
    InitNode(owner, aux, node, arg6);
    node->instantiated = 1;
    reinterpret_cast<char*>(node)[0x196] = GetUseVariationTint();

    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNodeBlueprint* blueprint = children[i];
        ObjectNode* child = blueprint->Instantiate(cursor, aux, owner, crustTarget, objectBlueprint, arg6);
        if (child)
            node->AddChild(child);
    }
    reinterpret_cast<calls::Object::AddLightNodeFn>(&calls::Object::AddLightNode)(owner, reinterpret_cast<char*>(node) + 0x180);
    return node;
}
