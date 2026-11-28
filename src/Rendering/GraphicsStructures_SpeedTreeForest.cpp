#include "GraphicsStructures/SpeedTreeForest.h"
#include <intrin.h>
#include "GraphicsStructures/SpeedTreeInstance.h"
#include <xmmintrin.h>
#include "Graphics/GraphicsDriver.h"
#include <vector>

template <>
std::vector<GraphicsStructures::SpeedTreeInstance *>::iterator std::vector<
    GraphicsStructures::SpeedTreeInstance *>::begin();

__declspec(noinline) bool GraphicsStructures::SpeedTreeInstance::IsVisible()
{
    return visible;
}

__declspec(noinline) bool GraphicsStructures::SpeedTreeModel::IsEnabled() const
{
    unsigned char r = (unsigned char)(flags >> 0x1a);
    r = ~r;
    r = r & 1;
    return r;
}

using namespace GraphicsStructures;

// From
// src/Rendering/0x00533140_GraphicsStructures_SpeedTreeForest_DrawModelGroup.cpp
// FUNCTION: 0x00533140
void GraphicsStructures::SpeedTreeForest::DrawModelGroup(void *context, ModelGroup *group, int kind)
{
    if (group != 0 && static_cast<SpeedTreeModel *>(group->model)->IsEnabled())
    {
        unsigned count = group->pendingInstances.InlineSize();
        typedef SpeedTreeInstance **(std::vector<SpeedTreeInstance *>::*FirstFn)();
        std::vector<SpeedTreeInstance *> &list = group->pendingInstances;
        SpeedTreeInstance **base =
            (list.*reinterpret_cast<FirstFn>(
                       static_cast<std::vector<SpeedTreeInstance *>::iterator (std::vector<SpeedTreeInstance *>::*)()>(
                           &std::vector<SpeedTreeInstance *>::begin)))();
        if (static_cast<SpeedTreeModel *>(group->model)->SelectKind(kind))
        {
            unsigned i = 0;
            if (count > 0)
            {
                do
                {
                    SpeedTreeInstance *inst = base[i];
                    if (inst->IsVisible())
                        static_cast<SpeedTreeModel *>(group->model)->DrawInstance(inst, context);
                    ++i;
                } while (i < count);
            }
        }
    }
}
