// Candidate for 0x0079D690 VfxManager::AttachToOwnerModel

#include "TwoDimArrayCache.h"  // verified class header (tools/adopt.py)
#define TwoDimArrayCache VisualEffectCacheBase
#include "VisualEffectCache.h"  // verified class header (tools/adopt.py)
#undef TwoDimArrayCache
class Virt {
public:
    virtual void* v00(); virtual void* v04(); virtual void* v08(); virtual void* v0C();
    virtual void* v10(); virtual void* v14(); virtual void* v18(unsigned int x); virtual void* v1C();
    virtual void* v20(); virtual void* v24(); virtual void* v28(); virtual void* v2C();
    virtual void* v30(); virtual void* v34(unsigned int* out); virtual void* v38(); virtual void* v3C();
    virtual void* v40(); virtual void* v44(); virtual void* v48(); virtual void* v4C();
    virtual void* v50(); virtual void* v54(); virtual void* v58(); virtual void* v5C();
    virtual void* v60(); virtual void* v64(); virtual void* v68(); virtual void* v6C();
    virtual void* v70(); virtual void* v74(); virtual void* v78(); virtual void* v7C();
    virtual bool v80(); virtual void* v84(); virtual void* v88(); virtual void* v8C();
    virtual void* v90(); virtual void* v94(); virtual void* v98(); virtual void* v9C();
    virtual void* vA0(); virtual void* vA4(); virtual void* vA8(); virtual void* vAC();
    virtual void* vB0(); virtual void* vB4(); virtual void* vB8(); virtual void* vBC();
    virtual void* vC0(); virtual void* vC4(); virtual void* vC8(); virtual void* vCC();
    virtual void* vD0(); virtual void vD4(void* scene); virtual bool vD8(void* scene); virtual bool vDC(void* scene);
    virtual void* vE0(); virtual void* vE4(); virtual void* vE8(); virtual void* vEC();
    virtual void* vF0(); virtual void* vF4(); virtual void* vF8(); virtual void* vFC();
    virtual void* v100(); virtual void* v104(); virtual void* v108(); virtual void* v10C();
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern VisualEffectCache g_visualEffectCache;
extern CClientExoApp* g_clientExoApp;

class VfxManager {
public:
    static bool __stdcall AttachToOwnerModel(void* effect, unsigned int ownerId, void* ownerModel);
};

// FUNCTION: 0x0079D690
bool __stdcall VfxManager::AttachToOwnerModel(void* effect, unsigned int ownerId, void* ownerModel)
{
    Virt* owner = (Virt*)g_clientExoApp->GetObjectById(ownerId);
    if (owner != 0) {
        Virt* model = (Virt*)owner->v10C();
        if (ownerModel != 0) {
            model = (Virt*)ownerModel;
        }
        if (model != 0) {
            void* sub = ((Virt*)((char*)effect + 0x70))->v60();
            Virt* scene = *(Virt**)((char*)*(void**)((char*)sub + 0x18) + 4);
            if (scene != 0) {
                unsigned int key = *(unsigned int*)((char*)effect + 0x44c);
                unsigned char flag = ((unsigned char*)((TwoDimArrayCache&)g_visualEffectCache).GetEntry(key))[0xe];
                bool ready = scene->v80();
                if (flag != 0 && ready) {
                    bool r = model->vDC(scene);
                    *((char*)effect + 0x440) = 1;
                    return r;
                }
                model->vD4(scene);
                __declspec(align(16)) struct Scratch { unsigned int a, b, c, d; } scratch;
                scene->v18((unsigned int)model->v34(&scratch.a));
                return true;
            }
        }
    }
    return false;
}
