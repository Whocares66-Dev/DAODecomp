#include "GraphicsStructures/SpeedTreeForest/ModelGroup.h"  // verified class header (tools/adopt.py)
#include "Math/AABB.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {
class SpeedTreeInstance;
namespace SpeedTreeForest {
class ModelGroup;
}
}

class SpeedTree {
public:
    void RemakeBounds();
    void GrowBoundsByInstance(GraphicsStructures::SpeedTreeInstance* inst);
private:
    int pad0[0x38 / 4];
    ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup*> groups;
    int pad1[(0x4a0 - 0x48) / 4];
    Math::AABB bounds;
};

// FUNCTION: 0x005328E0
void SpeedTree::RemakeBounds()
{
    float hi = 1000000.0f;
    float lo = -1000000.0f;
    bounds.min.x = hi;
    Math::AABB* box = &bounds;
    box->min.y = hi;
    box->min.z = hi;
    box->UpdateCenter();
    box->max.x = lo;
    box->max.y = lo;
    box->max.z = lo;
    box->UpdateCenter();

    for (unsigned int i = 0; i < groups.size(); ++i) {
        GraphicsStructures::SpeedTreeForest::ModelGroup* grp = *groups.GetOrDefault(i);
        // VC8 vector storage: first and last follow the container proxy.
        for (unsigned int j = 0; j < grp->instances.size(); ++j) {
            GrowBoundsByInstance(*grp->instances.GetOrDefault(j));
        }
    }
}
