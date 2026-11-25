#include <intrin.h>
#include "GraphicsStructures/SpeedTreeForest.h"
#include "GraphicsStructures/SpeedTreeInstance.h"
template<> void std::vector<unsigned int>::push_back(const unsigned int&);

// FUNCTION: 0x005370A0
void GraphicsStructures::SpeedTreeForest::AddInstance(GraphicsStructures::SpeedTreeInstance* __restrict instance)
{
    const unsigned int* __restrict value = (const unsigned int*)&instance;
    void* p = instance;
    if (p) {
        GrowBoundsByInstance(static_cast<GraphicsStructures::SpeedTreeInstance*>(p));
        p = static_cast<GraphicsStructures::SpeedTreeInstance*>(p)->model;
        ModelGroup* group = GetModelGroup(static_cast<SpeedTreeModel*>(p));

        reinterpret_cast<std::vector<unsigned int>&>(group->instances).push_back(*value);
        _ReadWriteBarrier();
    }
}
