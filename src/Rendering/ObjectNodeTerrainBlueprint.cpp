#include "GraphicsStructures/ObjectNodeTerrainBlueprint.h"

#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeTerrain.h"

// FUNCTION: 0x0058C460
GraphicsStructures::ObjectNodeTerrainBlueprint::ObjectNodeTerrainBlueprint()
{
}

// FUNCTION: 0x0058C4E0
GraphicsStructures::ObjectNodeTerrainBlueprint::~ObjectNodeTerrainBlueprint()
{
}

// FUNCTION: 0x005B1E80
unsigned GraphicsStructures::ObjectNodeTerrainBlueprint::GetNodeSize()
{
    return 1136;
}

// FUNCTION: 0x005B22A0
void GraphicsStructures::ObjectNodeTerrainBlueprint::GetMemoryFootprint(int *size, int *extra)
{
    int *totalSize = size;
    *totalSize = 0;
    int *extraSize = extra;
    *extraSize = 0;
    *totalSize = *totalSize + 0x190;
    *totalSize = *totalSize + name0.size() * sizeof(wchar_t);
    *totalSize = *totalSize + name1.size() * sizeof(wchar_t);
    *totalSize = *totalSize + name2.size() * sizeof(wchar_t);
    ObjectNodeBlueprint::GetMemoryFootprint(reinterpret_cast<int *>(&size), reinterpret_cast<int *>(&extra));
    *totalSize = *totalSize + (int)size;
    *extraSize = *extraSize + (int)extra;
}

// FUNCTION: 0x005B2B90
GraphicsStructures::ObjectNode *GraphicsStructures::ObjectNodeTerrainBlueprint::Instantiate(
    char **cursor, void *auxiliary, Object *owner, Object *target, ObjectBlueprint *objectBlueprint, int *readerWord)
{
    ObjectNodeTerrain *node = ObjectNodeTerrain::Create(*cursor, owner, this);
    *cursor += sizeof(ObjectNodeTerrain);
    InitNode(owner, auxiliary, node, readerWord);

    Graphics::MaterialObjectManager *manager = Graphics::MaterialObjectManager::Get();
    if (node->materialInstance != 0)
        delete node->materialInstance;
    node->materialInstance = static_cast<Graphics::MaterialObjectInstance *>(manager->CreateInstance(&name1));
    if (node->materialInstance == 0)
    {
        node->materialInstance = static_cast<Graphics::MaterialObjectInstance *>(
            manager->CreateInstance(Graphics::MaterialObjectManager::GetDefaultMaterialName()));
    }

    const unsigned count = children.size();
    for (unsigned i = 0; i < count; ++i)
    {
        ObjectNode *child = children[i]->Instantiate(cursor, auxiliary, owner, target, objectBlueprint, readerWord);
        if (child != 0)
            node->AddChild(child);
    }
    owner->AddRenderableNode(&static_cast<Graphics::IRenderableNode &>(*node));
    return node;
}
