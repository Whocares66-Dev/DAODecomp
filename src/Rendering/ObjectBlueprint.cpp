#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"

// the exe calls the list's push_back out of line (0x0054B3E0)
namespace std
{
template <>
void list<GraphicsStructures::ObjectNodeBlueprint*>::push_back(GraphicsStructures::ObjectNodeBlueprint* const& value);
}

// From src/Rendering/0x00567E90_GraphicsStructures_ObjectBlueprint_ObjectBlueprint.cpp
// FUNCTION: 0x00567E90
GraphicsStructures::ObjectBlueprint::~ObjectBlueprint()
{
    delete rootNodeBlueprint;
}

// From src/Rendering/0x00568A30_GraphicsStructures_ObjectBlueprint_ObjectBlueprint.cpp
// FUNCTION: 0x00568A30
GraphicsStructures::ObjectBlueprint::ObjectBlueprint()
    : meshNames(0)
    , meshes(0)
    , rootNodeBlueprint(0)
    , faceFxActor(0)
    , unk6C(1)
    , instanceCount(0)
    , intArraySize(0)
    , sortExportValues(false)
    , exportValueCount(0)
    , exports(0)
    , hasRemoteMaterial(false)
    , remoteMaterialInvertFresnel(false)
    , remoteMaterialFresnelFalloff(1.0f)
    , remoteMaterialTint(1.0f, 1.0f, 1.0f, 1.0f)
    , remoteMaterialAlpha(0.0f)
    , presimulateTime(0.0f)
    , boxMin(0.0f, 0.0f, 0.0f, 0.0f)
    , boxMax(0.0f, 0.0f, 0.0f, 0.0f)
    , unk100(0.0f)
    , unk104(0)
{
}

// From src/Rendering/0x00567BE0_GraphicsStructures_ObjectBlueprint_FindNodeByName.cpp
// FUNCTION: 0x00567BE0
GraphicsStructures::ObjectNodeBlueprint* GraphicsStructures::ObjectBlueprint::FindNodeByName(
    const ECBase::ECString& name)
{
    Core::ListQueue<ObjectNodeBlueprint*> queue(0);
    ObjectNodeBlueprint* node = rootNodeBlueprint;
    while (node) {
        if (*node->GetAddress_0xC0() == name)
            return node;
        ECBase::ECDynArray<ObjectNodeBlueprint*>& children = node->children;
        for (ObjectNodeBlueprint** it = children.Begin(); it != children.End(); ++it)
            queue.push_back(*it);
        node = queue.PopFront();
    }
    return 0;
}
