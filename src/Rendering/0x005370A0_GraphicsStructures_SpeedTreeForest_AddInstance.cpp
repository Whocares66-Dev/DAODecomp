#include <intrin.h>
#include "GraphicsStructures/SpeedTreeForest/ModelGroup.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/SpeedTreeInstance.h"
template<> void std::vector<unsigned int>::push_back(const unsigned int&);


class SpeedTree { public: void GrowBoundsByInstance(GraphicsStructures::SpeedTreeInstance* instance); };
namespace GraphicsStructures {
class SpeedTreeModel;
class SpeedTreeForestState;
namespace SpeedTreeForest {
// MSVC passes this aggregate on the stack and the forest pointer in ECX.
struct ModelArgument { SpeedTreeModel* model; };
ModelGroup* __fastcall GetModelGroup(SpeedTreeForestState* forest, ModelArgument model);
}
class SpeedTreeForestState : public SpeedTree {
public:
    void AddInstance(GraphicsStructures::SpeedTreeInstance* __restrict instance);

};
}
// FUNCTION: 0x005370A0
void GraphicsStructures::SpeedTreeForestState::AddInstance(GraphicsStructures::SpeedTreeInstance* __restrict instance)
{
    const unsigned int* __restrict value = (const unsigned int*)&instance;
    void* p = instance;
    if (p) {
        GrowBoundsByInstance(static_cast<GraphicsStructures::SpeedTreeInstance*>(p));
        p = static_cast<GraphicsStructures::SpeedTreeInstance*>(p)->model;
        SpeedTreeForest::ModelArgument model = {static_cast<SpeedTreeModel*>(p)};
        SpeedTreeForest::ModelGroup* group = SpeedTreeForest::GetModelGroup(this, model);

        reinterpret_cast<std::vector<unsigned int>&>(group->instances).push_back(*value);
        _ReadWriteBarrier();
    }
}
