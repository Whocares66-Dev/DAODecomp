#include <intrin.h>
namespace std {
template<class T> struct vector;

// ModelGroup embeds this specialization, so declare its member before the header.
template<> struct vector<unsigned int> {
    int pad[4];
    vector(unsigned int n = 0);
    ~vector() throw();
    void push_back(const unsigned int& value);
};
}

#include "GraphicsStructures/SpeedTreeForest/ModelGroup.h"  // verified class header (tools/adopt.py)
struct SpeedTreeInstance { int pad0[4]; void* model; };
class SpeedTree { public: void GrowBoundsByInstance(SpeedTreeInstance* instance); };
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
    void AddInstance(SpeedTreeInstance* __restrict instance);

};
}
// FUNCTION: 0x005370A0
void GraphicsStructures::SpeedTreeForestState::AddInstance(SpeedTreeInstance* __restrict instance)
{
    const unsigned int* __restrict value = (const unsigned int*)&instance;
    void* p = instance;
    if (p) {
        GrowBoundsByInstance(static_cast<SpeedTreeInstance*>(p));
        p = static_cast<SpeedTreeInstance*>(p)->model;
        SpeedTreeForest::ModelArgument model = {static_cast<SpeedTreeModel*>(p)};
        SpeedTreeForest::ModelGroup* group = SpeedTreeForest::GetModelGroup(this, model);

        group->instances.push_back(*value);
        _ReadWriteBarrier();
    }
}
