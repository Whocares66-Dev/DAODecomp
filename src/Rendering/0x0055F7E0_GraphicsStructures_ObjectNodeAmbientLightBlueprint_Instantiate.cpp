#include "GraphicsStructures/ObjectNode.h"

namespace GraphicsStructures {

// The shared blueprint declaration exposes the first word as unk0.
struct BlueprintDispatch {
    void* footprintSlots[2];
    ObjectNode* (__thiscall* Instantiate)(ObjectNodeBlueprint*, void**, void*, Object*, void*, void*, void*);
    void* slots0C[7];
    unsigned char (__thiscall* GetUseVariationTint)(ObjectNodeBlueprint*);
};

typedef ECBase::ECDynArray<ObjectNodeBlueprint*> Children;

inline ObjectNodeBlueprint*& childAt(Children& children, unsigned i)
{
    ObjectNodeBlueprint** first = children.first;
    if (i < children.size()) {
        _ReadWriteBarrier();
        return first[i];
    }
    return Children::s_default;
}

class ObjectNodeAmbientLightBlueprint : public ObjectNodeBlueprint {
public:
    ObjectNode* Instantiate(void** cursor, void* aux, Object* owner, void* crustTarget, void* objectBlueprint, void* arg6);
    static void* ConstructNode(void* memory, void* owner, void* blueprint);

    struct Color { float x, y, z, w; } color;
};

// Bind the two member calls omitted from the shared header to their VC8 symbols.
namespace calls {
namespace ObjectNodeBlueprint {
void InitNode();
typedef void (__thiscall* InitNodeFn)(GraphicsStructures::ObjectNodeBlueprint*, void*, void*, void*, void*);
}
namespace Object {
void AddLightNode();
typedef void (__thiscall* AddLightNodeFn)(GraphicsStructures::Object*, void*);
}
}

#pragma comment(linker, "/alternatename:?InitNode@ObjectNodeBlueprint@calls@GraphicsStructures@@YAXXZ=?InitNode@ObjectNodeBlueprint@GraphicsStructures@@QAEXPAX000@Z")
#pragma comment(linker, "/alternatename:?AddLightNode@Object@calls@GraphicsStructures@@YAXXZ=?AddLightNode@Object@GraphicsStructures@@QAEXPAX@Z")

}

// FUNCTION: 0x0055F7E0
GraphicsStructures::ObjectNode* GraphicsStructures::ObjectNodeAmbientLightBlueprint::Instantiate(void** cursor, void* aux, Object* owner, void* crustTarget, void* objectBlueprint, void* arg6)
{
    ObjectNode* node = static_cast<ObjectNode*>(ConstructNode(*cursor, owner, this));
    *cursor = static_cast<char*>(*cursor) + 0x1b0;
    *reinterpret_cast<Color*>(reinterpret_cast<char*>(node) + 0x1a0) = color;
    reinterpret_cast<calls::ObjectNodeBlueprint::InitNodeFn>(&calls::ObjectNodeBlueprint::InitNode)(this, owner, aux, node, arg6);
    node->instantiated = 1;
    reinterpret_cast<char*>(node)[0x196] = reinterpret_cast<BlueprintDispatch*>(unk0)->GetUseVariationTint(this);

    Children& children = *reinterpret_cast<Children*>(reinterpret_cast<char*>(this) + 0xf8);
    unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNodeBlueprint* blueprint = childAt(children, i);
        ObjectNode* child = reinterpret_cast<BlueprintDispatch*>(blueprint->unk0)->Instantiate(blueprint, cursor, aux, owner, crustTarget, objectBlueprint, arg6);
        if (child)
            node->AddChild(child);
    }
    reinterpret_cast<calls::Object::AddLightNodeFn>(&calls::Object::AddLightNode)(owner, reinterpret_cast<char*>(node) + 0x180);
    return node;
}
