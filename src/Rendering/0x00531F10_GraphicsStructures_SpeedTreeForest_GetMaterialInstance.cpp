#include "GraphicsStructures/SpeedTreeInstance.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeForest/ModelGroup.h"  // verified class header (tools/adopt.py)
struct SpeedTreeUnk10 {
    char pad0[0xd28];
    void* unkD28;
};

class SpeedTree {
public:
    void* GetMaterialInstance();
    char pad0[0x38];
    ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup*> groups;
};

// FUNCTION: 0x00531F10
void* SpeedTree::GetMaterialInstance()
{
    if (this->groups.size() != 0) {
        GraphicsStructures::SpeedTreeForest::ModelGroup* g = this->groups[0];
        if (g->instances.size() != 0) {
            GraphicsStructures::SpeedTreeInstance* inst = g->instances[0];
            return reinterpret_cast<SpeedTreeUnk10*>(inst->model)->unkD28;
        }
    }
    return 0;
}
