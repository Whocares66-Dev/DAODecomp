#include "GraphicsStructures/SpeedTreeForest/ModelGroup.h"

// FUNCTION: 0x00534B30
template<> void ECBase::ECDynArray<GraphicsStructures::SpeedTreeForest::ModelGroup*>::DeleteAll(bool freeStorage)
{
    unsigned count = size();
    for (unsigned i = 0; i < count; ++i)
        delete std::vector<GraphicsStructures::SpeedTreeForest::ModelGroup*>::operator[](i);
    if (freeStorage) {
        clear();
        std::vector<GraphicsStructures::SpeedTreeForest::ModelGroup*> empty;
        empty.swap(*this);
    } else {
        resize(0, 0);
    }
}
