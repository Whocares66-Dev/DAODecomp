#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "GraphicsStructures/ExportValue.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "GraphicsStructures/RemoteMaterial.h"
#include "FacialAnimation/FacialAnimationManager.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "Renderer/LightStatePool.h"
#include "Math/Matrix4x4f.h"
#include <algorithm>
#include <functional>

typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BlueprintPointer;
typedef ECBase::ECDynArray<BlueprintPointer> BlueprintParts;

template<> void std::vector<GraphicsStructures::ExportValue>::resize(size_type);
template<> void std::vector<GraphicsStructures::ObjectNode*>::resize(size_type, GraphicsStructures::ObjectNode*);
template<> unsigned int std::vector<BlueprintPointer>::size() const;
template<> BlueprintParts& BlueprintParts::Assign(const BlueprintParts&);
template<> void std::_Sort(GraphicsStructures::ExportValue*, GraphicsStructures::ExportValue*, int,
                            std::less<GraphicsStructures::ExportValue>);

static __forceinline Math::Vector4f NormalizedBounds(const Math::Vector4f& value)
{
    Math::Vector4f bound(value);
    bound.NormalizeW();
    return bound;
}

// The entry at 0x005794E0 receives the manager and tail-calls its embedded pool.
__declspec(noinline) Renderer::LightState* GraphicsStructures::GraphicsStructuresManager::AcquireLightState()
{
    return reinterpret_cast<Renderer::LightStatePool*>(lightStatePool)->AcquireConstructed();
}

// FUNCTION: 0x00568590
GraphicsStructures::Object* GraphicsStructures::ObjectBlueprint::Instantiate(
    const ECBase::ECString& requestedName, unsigned int a, unsigned int b, int c,
    const BlueprintParts& parts)
{
    Object* object;
    {
        ECBase::ECString objectName(requestedName);
        if (objectName.empty()) {
            ++instanceCount;
            objectName = name;
            unsigned int dot = objectName.find_first_of(L".", 0);
            if (dot != ECBase::ECString::npos)
                objectName = objectName.CheckedSubstring(0, dot);
            if (instanceCount > 1)
                objectName = objectName + static_cast<long>(instanceCount);
        }

        object = new Object(objectName, a, b, c, false);
    }
    object->boundsMin.v = NormalizedBounds(boxMin).v;
    object->boundsMax.v = NormalizedBounds(boxMax).v;

    object->boneNodes.resize(intArraySize, 0);
    object->blueprint = BlueprintPointer(this);
    if (hasRemoteMaterial)
        object->remoteMaterial = new RemoteMaterial(object, remoteMaterialDecal, remoteMaterialTint,
            remoteMaterialFresnelFalloff, remoteMaterialInvertFresnel, remoteMaterialAlpha);

    unsigned int bytes = rootNodeBlueprint->GetTreeSize(0);
    for (unsigned int i = 0; i < parts.size(); ++i)
        bytes += const_cast<BlueprintParts&>(parts)[i].Get()->rootNodeBlueprint->GetFilteredTreeSize();

    char* cursor = static_cast<char*>(::operator new(bytes));
    object->exportValues.resize(exportValueCount);
    unsigned int nodeIndex = 0;
    object->rootNode = rootNodeBlueprint->Instantiate(&cursor, &nodeIndex, object, 0, this,
        reinterpret_cast<int*>(readerWord));
    for (unsigned int j = 0; j < parts.size(); ++j)
        const_cast<BlueprintParts&>(parts)[j].Get()->ExpandObjectBounds(object, &cursor);
    object->parts.Assign(parts);

    if (faceFxActor && !object->GetFacialAnimationPlayer()) {
        FacialAnimation::FacialAnimationPlayer* player = static_cast<FacialAnimation::FacialAnimationPlayer*>(
            FacialAnimation::FacialAnimationManager::Get()->CreatePlayer(faceFxActor));
        if (player)
            player->SetAnimatable(static_cast<FacialAnimation::IFaceAnimatable*>(object), true);
    }
    if (object->GetFlags() & 0x100) {
        Renderer::LightStateOwner* state = static_cast<Renderer::LightStateOwner*>(
            GraphicsStructuresManager::Get()->AcquireLightState());
        state->useOwnerBounds = true;
        state->Reset(1);
        object->SetLightState(state);
    }

    object->rootNode->AttachToObject();
    BuildExportValues(object);
    ObjectNode* root = object->rootNode;
    root->UpdateBindPose(Math::Matrix4x4f::GetIdentity());
    if (sortExportValues)
        std::sort(std::_Checked_base(object->exportValues.begin()), std::_Checked_base(object->exportValues.end()), std::less<ExportValue>());
    return object;
}
