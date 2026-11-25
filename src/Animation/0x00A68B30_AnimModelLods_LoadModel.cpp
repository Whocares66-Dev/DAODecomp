#include "AnimModelLods.h"
#include "Eclipse/IGraphicsInternal.h"

class Core {
public:
    template<class T> void* VectorAtOrEmpty(unsigned int index);
};

extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A68B30
bool AnimModelLods::LoadModel(void* modelNames, int async, int a, int b, int c, int d)
{
    bool result = false;
    ReleaseCurrentLod();
    ECBase::ECDynArray<ECBase::ECString> names(0);
    names.push_back(*(ECBase::ECString*)modelNames);
    CollectModelFiles(&names);
    int level = GetOwnerLodLevel();
    ECBase::ECDynArray<ECBase::ECString>* range = &lodNames[level];
    if (range->RawFirstRef() != 0 && (range->RawLastRef() - range->RawFirstRef()) != 0) {
        ECBase::ECString* elem = (ECBase::ECString*)((Core*)range)->VectorAtOrEmpty<std::wstring>(0);
        if (elem->size() > 0) {
            if ((char)d != 0) {
                RequestLodModel(level, 0, async, a, b, c);
                result = true;
            } else {
                Graphics::IBaseObject* model = g_graphics->CreateModelNode(*elem, *(const ECBase::ECString*)async, a, b, c);
                pendingModel = model;
                int ownerVal = owner->ownerLodLevel;
                result = ActivatePendingModel(0, ownerVal);
            }
        }
    }
    return result;
}
