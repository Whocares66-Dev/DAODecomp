#include "AnimModelLods.h"

typedef std::map<int, Graphics::IBaseObject*> LodModelMap;

static __forceinline void ClearLodMap(AnimModelLods* self, Map<int, ECBase::ECDynArray<unsigned int>*>& mapField)
{
    LodModelMap& models = reinterpret_cast<LodModelMap&>(mapField.entries);
    const int count = static_cast<int>(models.size());
    for (int i = 0; i < count; ++i) {
        self->Queue(models[i]);
    }
    models.clear();
}

// FUNCTION: 0x00A67FC0
void AnimModelLods::Reset()
{
    DeleteAllLodSlots();
    ReleaseCurrentModel(false);
    ClearLodMap(this, mapA);
    ClearLodMap(this, mapB);
    for (int level = 0; level < 4; ++level) {
        lodNames[level].Clear(false);
        lodHashes[level].Clear(false);
    }
}
