#include "SmartData/Attribute.h"
#include "CGameObject.h"
#include "ECBase/ECString.h"
// SEffectsHolder's legacy one-parameter vector is distinct from the STL vector.
#define vector EffectStorageVector
// The SDK and VC8 intrinsics declare these with incompatible pointer types.
#define _interlockedbittestandset vc8_interlockedbittestandset
#define _interlockedbittestandreset vc8_interlockedbittestandreset
#include "SEffectsHolder.h"
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#undef vector

class ModelInstance {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual ECBase::ECString* GetName();
};

class AnimModelLods {
public:
    int pad0;
    ModelInstance* currentModel;
};

class AnimBase {
public:
    virtual void vf00();
    int pad0[(0x18 - 4) / 4];
    AnimModelLods* modelLods;
    char pad1[0x160 - 0x1C];
    void (*modelActivatedCallback)();
    void* modelActivatedCallbackArg;
    bool LoadModel(void* a, void* name, void* b, void* c, void* d, void* e, void* f);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    char pad0[0x258];
    unsigned char field258;
};

class CClientExoApp {
public:
    int GetGameMode();
};
extern CClientExoApp* g_clientExoApp;

class LodManager {
public:
    int BandOfObject(void* obj, bool flag);
};
extern LodManager g_lodManager;

class CCObject : public CGameObject {
public:
    bool CreateAnimBase(int arg);
    void SetSceneControlled(unsigned char scene);
    virtual unsigned char SetModelLodLevel(int level);
};

class PlaceableEffects : public SEffectsHolder {
public:
    virtual unsigned int Get();
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int);
    virtual void* GetObjectTimer();
};

class CCPlaceable : public CCObject {
public:
    char pad0[0x70 - sizeof(CCObject)];
    PlaceableEffects effects;
    char pad1[0x120 - 0x70 - sizeof(PlaceableEffects)];
    int position[4];
    char pad2[0x140 - 0x130];
    int placementRotation[4];
    void ReleaseAnimationState();
    static void OnModelReadyCallback();
    int LoadModel(void* param_1, void* param_2);
};

// FUNCTION: 0x00752600
int CCPlaceable::LoadModel(void* param_1, void* param_2)
{
    CreateAnimBase(1);
    AnimBase* anim = (AnimBase*)effects.GetAnimation();
    anim->modelActivatedCallbackArg = (void*)CGameObject_data.Get();
    anim->modelActivatedCallback = &CCPlaceable::OnModelReadyCallback;
    AnimModelLods* lods = anim->modelLods;
    ModelInstance* cur = lods->currentModel;
    if (cur != 0) {
        if (cur->GetName()->operator==(*(ECBase::ECString*)param_1)) {
            return 1;
        }
        ReleaseAnimationState();
    }
    if (EclipseGame::Get()->field258 == 0) {
        SetSceneControlled(1);
        void** vt = *(void***)this;
        int band = g_lodManager.BandOfObject(this, g_clientExoApp->GetGameMode() == 9);
        typedef unsigned char (__thiscall *SetLodFn)(void*, int);
        ((SetLodFn)vt[0x144 / 4])(this, band);
    }
    void* g1 = (void*)CGameObject_data.Get();
    void* g2 = (void*)CGameObject_data.Get();
    return anim->LoadModel(param_1, g2, g1, (void*)4, position, placementRotation, param_2) != 0;
}
