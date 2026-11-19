// Candidate for 0x00A67860 AnimBaseVFX::LoadModel.

namespace Multithreading {
    unsigned int GetCurrentThreadId();
}

extern unsigned int g_graphicsThreadId;
extern unsigned char g_vfxModelLoadInProgress;

class AnimModelLods {
public:
    bool LoadModel(void* modelNames, void* async, unsigned int a, unsigned int b, unsigned int c, int d);
    bool LoadCrustModel(int a, int b, int c, int d, int e, void* crustTarget);
};

class AnimBase {
public:
    virtual ~AnimBase();  // slot 0
    virtual void AddToScene(void* scene);
    virtual void RemoveFromScene();
    virtual bool SetHeraldryMap(unsigned char index, void* texture);
    virtual bool SetTintMask(void* meshName, void* texture);
    virtual bool ApplyMaterialOverrides(void* overrides);
    virtual bool AddModelByName(void* name, int flag);
    virtual void Unload();
    virtual void SetOpacity(float a, int b);
    virtual void SetTintColor(void* color, bool skipCompare);
    virtual void SetColorAlpha(float a);
    virtual void SetColor(void* vec4);
    virtual void ForwardModel134(int arg);
    virtual unsigned int GetModelStateBits();
    virtual void SetFlaggedMeshValue();
    virtual void ForwardModel37(unsigned param_1);
    virtual void UpdateModelLoads();
    virtual void LodLevelFromBand();
    virtual void ReleaseModelLod();
    virtual void SetModelFlags();
    virtual void ClearModelFlags();
    virtual bool SetWeaponTrailsEnabled(bool enabled);  // slot 21 (+0x54)
    int pad0[3];
    unsigned char flags;  // +0x10
    char pad1[3];
    void* sceneInstance;  // +0x14
    AnimModelLods* modelLods;  // +0x18
};

class AnimBaseVFX : public AnimBase {
public:
    bool LoadModel(void* modelName, unsigned int a2, unsigned int a3, int zero, void* crustTarget, bool useCrust);
    virtual ~AnimBaseVFX();  // override: slot 0 (+0x0)
};

// FUNCTION: 0x00A67860
bool AnimBaseVFX::LoadModel(void* modelName, unsigned int a2, unsigned int a3, int zero, void* crustTarget, bool useCrust)
{
    bool result = false;
    bool isGraphics = Multithreading::GetCurrentThreadId() == g_graphicsThreadId;
    if (isGraphics) {
        g_vfxModelLoadInProgress = 1;
    }
    if (useCrust == 1) {
        if (crustTarget != 0) {
            result = modelLods->LoadCrustModel((int)modelName, (int)modelName, a2, a3, zero, crustTarget);
        }
    } else {
        result = modelLods->LoadModel(modelName, modelName, a2, a3, zero, 0);
    }
    if (isGraphics) {
        g_vfxModelLoadInProgress = 0;
    }
    SetWeaponTrailsEnabled(true);
    return result;
}
