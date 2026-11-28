#include "GraphicsStructures/Object.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/ObjectNodeEmitterGroupBlueprint.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitterGroup.h"
#include <new>

// FUNCTION: 0x005B3260
GraphicsStructures::ObjectNodeEmitterGroupBlueprint::ObjectNodeEmitterGroupBlueprint()
{
}

// FUNCTION: 0x005B32C0
GraphicsStructures::ObjectNodeEmitterGroupBlueprint::~ObjectNodeEmitterGroupBlueprint()
{
}

// FUNCTION: 0x005B3330
unsigned GraphicsStructures::ObjectNodeEmitterGroupBlueprint::GetNodeSize()
{
    return 592;
}

// FUNCTION: 0x005B3340
void GraphicsStructures::ObjectNodeEmitterGroupBlueprint::GetMemoryFootprint(int *size, int *extra)
{
    int a;
    int b;
    *size = 0;
    *extra = 0;
    *size += 0x150;
    ObjectNodeBlueprint::GetMemoryFootprint(&a, &b);
    *size += a;
    *extra += b;
}

// FUNCTION: 0x005B3380
void *__cdecl GraphicsStructures::ObjectNodeEmitterGroupBlueprint::ConstructNode(void *memory, void *a, void *b)
{
    return new (memory)
        ObjectNodeEmitterGroup((GraphicsStructures::Object *)(a), (GraphicsStructures::ObjectNodeBlueprint *)(b));
}

// FUNCTION: 0x005B3400
void GraphicsStructures::ObjectNodeEmitterGroupBlueprint::AttachToObject(void *a1, void *groupNode)
{
    GraphicsStructures::ObjectNode *node = (GraphicsStructures::ObjectNode *)groupNode;
    unsigned int count = node->GetChildCount();
    for (unsigned int index = 0; index < count; ++index)
    {
        GraphicsStructures::ObjectNode *child = (GraphicsStructures::ObjectNode *)node->GetChild(index);
        Graphics::IRenderableNode *n =
            reinterpret_cast<Graphics::IRenderableNode *(__thiscall *)(GraphicsStructures::ObjectNode *)>(
                (*reinterpret_cast<void ***>(child))[11])(child);
        if (n != 0 && ((n->GetKind() & 6) != 0 || (n->GetKind() & 7) != 0 || (n->GetKind() & 0x13) != 0 ||
                       (n->GetKind() & 0x14) != 0))
        {
            GraphicsStructures::ObjectNodeEmitter *emitter =
                (GraphicsStructures::ObjectNodeEmitter *)((char *)n - 0x180);
            static_cast<ObjectNodeEmitterGroup *>(groupNode)->AddEmitter(emitter);
            Graphics::IRenderableNode &r = *reinterpret_cast<Graphics::IRenderableNode *>((char *)emitter + 0x180);
            unsigned int oldFlags = r.flags;
            unsigned int newFlags = oldFlags | 0x8000;
            r.flags = newFlags;
            if (newFlags != oldFlags)
            {
                r.SyncUmbraProperties(oldFlags);
            }
        }
    }
}

// FUNCTION: 0x005B34B0
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeEmitterGroupBlueprint::Instantiate(
    char **cursor, void *a2, Object *owner, Object *a4, ObjectBlueprint *a5, int *a6)
{
    ObjectNodeEmitterGroup *node = static_cast<ObjectNodeEmitterGroup *>(ConstructNode(*cursor, owner, this));
    *cursor += GetNodeSize();
    node->unk1AC = reinterpret_cast<int>(this);
    InitNode(owner, a2, node, a6);
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    if (node->materialInstance != 0)
    {
        delete node->materialInstance;
    }
    node->materialInstance = static_cast<Graphics::MaterialObjectInstance *>(mgr->CreateInstance(&name2));
    const unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNode *child = children[i]->Instantiate(cursor, a2, owner, a4, a5, a6);
        if (child != 0)
        {
            node->AddChild(child);
        }
    }
    owner->AddRenderableNode(&static_cast<Graphics::IRenderableNode &>(*node));
    return node;
}
