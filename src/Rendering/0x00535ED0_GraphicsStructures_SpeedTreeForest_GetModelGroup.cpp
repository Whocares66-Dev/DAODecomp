#include "GraphicsStructures/SpeedTreeForest/ModelGroup.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {
class SpeedTreeModel;


class SpeedTreeForestState {
public:
    typedef GraphicsStructures::SpeedTreeForest::ModelGroup ModelGroup;

    ModelGroup* GetModelGroup(SpeedTreeModel* model);
    __forceinline void RegisterGroup(ModelGroup* group, SpeedTreeModel* model, ModelGroup* const& entry) {
        group->model = model;
        lastGroup = group;
        modelGroups.push_back(entry);
    }
    char pad0[0x38];
    ECBase::ECDynArray<ModelGroup*> modelGroups;
    char pad48[0x20];
    ModelGroup* lastGroup;
};
}

// FUNCTION: 0x00535ED0
GraphicsStructures::SpeedTreeForest::ModelGroup* GraphicsStructures::SpeedTreeForestState::GetModelGroup(SpeedTreeModel* model)
{
    if (lastGroup && lastGroup->model == model)
        return lastGroup;

    unsigned count = modelGroups.size();
    ModelGroup** groups = modelGroups.Begin();
    for (unsigned i = 0; i < count; ++i) {
        if (groups[i]->model == model) {
            lastGroup = groups[i];
            return lastGroup;
        }
    }

    ModelGroup* group = new ModelGroup;
    RegisterGroup(group, model, group + 0);
    return group;
}

