#include "AnimModelLods.h"
#include "Eclipse/IGraphicsInternal.h"

extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A68C60
bool AnimModelLods::LoadModels(void* modelNames, const ECBase::ECString& name, int b, int c, int d, int async, void* readyModel)
{
    bool result = false;
    ReleaseCurrentLod();
    CollectModelFiles((ECBase::ECDynArray<ECBase::ECString>*)modelNames);
    int level = GetOwnerLodLevel();
    ECBase::ECDynArray<ECBase::ECString>* r = &lodNames[level];
    if (r->RawFirstRef() != 0 && (r->RawLastRef() - r->RawFirstRef()) != 0) {
        if (readyModel == 0) {
            if ((char)async != 0) {
                RequestLodModel(level, 0, (int)&name, b, c, d);
                result = true;
            } else {
                pendingModel = (Graphics::IBaseObject*)g_graphics->CreateModelNodeFromNames(r, (void*)&name, (void*)b, (void*)c, (void*)d);
                AnimBase* o = owner;
                result = ActivatePendingModel(0, o->ownerLodLevel);
            }
        } else {
            AnimBase* o = owner;
            pendingModel = (Graphics::IBaseObject*)readyModel;
            int lvl = o->ownerLodLevel;
            result = ActivatePendingModel(0, lvl);
        }
    }
    return result;
}
