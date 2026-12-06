#include "PCH/CorePCH.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/SpeedTreeForest.h"

// FUNCTION: 0x00534B30
template <>
inline __declspec(noinline) void ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::DeleteAll(
    bool freeStorage)
{
    unsigned count = size();
    for (unsigned i = 0; i < count; ++i)
        delete std::vector<GraphicsStructures::SpeedTreeForest::ModelGroup *>::operator[](i);
    if (freeStorage)
    {
        clear();
        std::vector<GraphicsStructures::SpeedTreeForest::ModelGroup *> empty;
        empty.swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}

extern __declspec(selectany) void (
    ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::*const g_emit_ModelGroupPtr_DeleteAll)(
    bool) = &ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup *>::DeleteAll;
