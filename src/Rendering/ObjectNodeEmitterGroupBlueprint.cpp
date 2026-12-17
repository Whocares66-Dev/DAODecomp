#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/Object.h"
#include "Graphics/MaterialObjectManager.h"
#include "Graphics/MaterialObjectInstance.h"
#include "GraphicsStructures/ObjectNodeEmitterGroupBlueprint.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitterGroup.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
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
    return sizeof(ObjectNodeEmitterGroup);
}

// FUNCTION: 0x005B3340
void GraphicsStructures::ObjectNodeEmitterGroupBlueprint::GetMemoryFootprint(int *size, int *extra)
{
    int a;
    int b;
    *size = 0;
    *extra = 0;
    *size += sizeof(*this);
    ObjectNodeBlueprint::GetMemoryFootprint(&a, &b);
    *size += a;
    *extra += b;
}

// FUNCTION: 0x005B3380
GraphicsStructures::ObjectNodeEmitterGroup *GraphicsStructures::ObjectNodeEmitterGroupBlueprint::ConstructNode(
    void *memory, Object *owner, ObjectNodeBlueprint *blueprint)
{
    return new (memory) ObjectNodeEmitterGroup(owner, blueprint);
}

// FUNCTION: 0x005B33E0 GraphicsStructures::ObjectNodeEmitterGroupBlueprint::`scalar deleting destructor'

// FUNCTION: 0x005B3400
void GraphicsStructures::ObjectNodeEmitterGroupBlueprint::AttachToObject(Object *owner,
                                                                         GraphicsStructures::ObjectNode *groupNode)
{
    unsigned int count = groupNode->GetChildCount();
    for (unsigned int index = 0; index < count; ++index)
    {
        GraphicsStructures::ObjectNode *child = groupNode->GetChild(index);
        Graphics::IRenderableNode *renderable = child->vf2C();
        if (renderable != 0 && ((renderable->GetKind() & 6) != 0 || (renderable->GetKind() & 7) != 0 ||
                                (renderable->GetKind() & 0x13) != 0 || (renderable->GetKind() & 0x14) != 0))
        {
            GraphicsStructures::ObjectNodeEmitter *emitter =
                static_cast<GraphicsStructures::ObjectNodeEmitter *>(renderable);
            static_cast<ObjectNodeEmitterGroup *>(groupNode)->AddEmitter(emitter);
            emitter->SetRenderFlag(0x8000, true);
        }
    }
}

// FUNCTION: 0x005B34B0
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeEmitterGroupBlueprint::Instantiate(
    char **cursor, unsigned int *auxiliary, Object *owner, Object *target, ObjectBlueprint *objectBlueprint,
    Graphics::GraphicsDriver *driver)
{
    ObjectNodeEmitterGroup *node = ConstructNode(*cursor, owner, this);
    *cursor += GetNodeSize();
    node->groupBlueprint = this;
    InitNode(owner, auxiliary, node, driver);
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    if (node->materialInstance != 0)
    {
        delete node->materialInstance;
    }
    node->materialInstance = mgr->CreateInstance(name2);
    const unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNode *child = children[i]->Instantiate(cursor, auxiliary, owner, target, objectBlueprint, driver);
        if (child != 0)
        {
            node->AddChild(child);
        }
    }
    owner->AddRenderableNode(node);
    return node;
}
