namespace ECBase {
class ECString {
public:
    bool operator==(void* other);
};
}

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
    ModelInstance* currentModel;  // +4
};

class AnimBase {
public:
    virtual void vf00();
    int pad0[(0x18 - 4) / 4];
    AnimModelLods* modelLods;  // +0x18
    char pad1[0x160 - 0x1C];
    void (*modelActivatedCallback)();  // +0x160
    void* modelActivatedCallbackArg;   // +0x164
    bool LoadModel(void* a, void* name, void* b, void* c, void* d, void* e, void* f);
};

namespace SmartData {
class Attribute {
public:
    void* Get();
    int unk0;
};
}

class SEffectsHolder {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual AnimBase* GetAnimation();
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

class CGameObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC();
    virtual void vfE0(); virtual void vfE4(); virtual void vfE8(); virtual void vfEC();
    virtual void vfF0(); virtual void vfF4(); virtual void vfF8(); virtual void vfFC();
    virtual void vf100(); virtual void vf104(); virtual void vf108(); virtual void vf10C();
    virtual void vf110(); virtual void vf114(); virtual void vf118(); virtual void vf11C();
    virtual void vf120(); virtual void vf124(); virtual void vf128(); virtual void vf12C();
    virtual void vf130(); virtual void vf134(); virtual void vf138(); virtual void vf13C();
    virtual void vf140();
};

class CCObject : public CGameObject {
public:
    bool CreateAnimBase(int arg);
    void SetSceneControlled(unsigned char scene);
    virtual unsigned char SetModelLodLevel(int level);  // slot 81 (+0x144)
};

// keeps its own CCPlaceable: C2621 member 'CCPlaceable::effects' of union 'CCPlaceable::<unnamed-tag>' has copy constructor
class CCPlaceable : public CCObject {
public:
    SmartData::Attribute attr;     // +4
    char pad0[0x70 - 8];
    SEffectsHolder effects;        // +0x70
    char pad1[0x120 - 0x74];
    int position[4];               // +0x120
    char pad2[0x140 - 0x130];
    int placementRotation[4];      // +0x140
    void ReleaseAnimationState();
    static void OnModelReadyCallback();
    int LoadModel(void* param_1, void* param_2);
};

// FUNCTION: 0x00752600
int CCPlaceable::LoadModel(void* param_1, void* param_2)
{
    CreateAnimBase(1);
    AnimBase* anim = effects.GetAnimation();
    anim->modelActivatedCallbackArg = attr.Get();
    anim->modelActivatedCallback = &CCPlaceable::OnModelReadyCallback;
    AnimModelLods* lods = anim->modelLods;
    ModelInstance* cur = lods->currentModel;
    if (cur != 0) {
        if (cur->GetName()->operator==(param_1)) {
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
    void* g1 = attr.Get();
    void* g2 = attr.Get();
    return anim->LoadModel(param_1, g2, g1, (void*)4, position, placementRotation, param_2) != 0;
}
