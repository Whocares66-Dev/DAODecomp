namespace Math {
class VectorUA4f {
public:
    float x;
    float y;
    float z;
    float w;
    VectorUA4f() {}
    VectorUA4f(float x, float y, float z, float w);
    VectorUA4f(const void* src);
};
}

class AnimModelLods {
public:
    int pad0;
    void* currentModel;
};

typedef void (__cdecl *ModelActivatedCallback)(void* arg, int param);

class AnimBase {
public:
    virtual ~AnimBase();
    virtual void AddToScene(void* scene);
    virtual void RemoveFromScene();
    virtual bool SetHeraldryMap(unsigned char index, void* texture);
    virtual bool SetTintMask(void* meshName, void* texture);
    virtual bool ApplyMaterialOverrides(void* overrides);
    virtual bool AddModelByName(void* name, int flag);
    virtual void Unload();
    virtual void SetOpacity(float a, int b);
    virtual void SetTintColor(const void* color, bool skipCompare);
    virtual void SetColorAlpha(float a);
    virtual void SetColor(void* vec4);
    virtual void ForwardModel134(int arg);
    virtual unsigned int GetModelStateBits();
    virtual void SetFlaggedMeshValue();
    virtual void ForwardModel37(unsigned int param_1);
    virtual void UpdateModelLoads();
    virtual void LodLevelFromBand();
    virtual void ReleaseModelLod();
    virtual void SetModelFlags();
    virtual void ClearModelFlags();
    virtual bool SetWeaponTrailsEnabled(bool enabled);
    virtual bool PlayAnimationById(unsigned int animId, float speed, float startOffset, float weight, float blend, void* treeName, bool startRootMotion);
    virtual bool PlayAnimationByName(void* name, void* treeName, float speed, float startOffset, float weight, float blend);
    virtual bool StopAnimationById(int id);
    virtual bool StopAnimation(void* clip, void* tree);
    virtual void StopAll();
    virtual bool ForwardClipGroup40(void* clips, float a, float b);
    virtual bool StopClipGroup(void* clips);
    virtual bool SetSpeed(void* name, float rate, void* treeName);
    virtual bool SetAnimationTime(void* clip, float t, void* tree, int flag);
    virtual void ForwardAnimatable30(int arg);
    virtual void SetModelVisibleFlag();
    virtual bool SetBlendCurve(void* name, void* curve, bool fadeIn, void* treeName);
    virtual bool SetWeight(void* name, float weight, float blend, void* treeName);
    virtual bool AddTree(void* tree, unsigned int flags);
    virtual bool AddTreeResource(unsigned long long treeRef);
    virtual bool RemoveTree(void* tree, unsigned int flags);
    virtual bool RemoveAllTrees();
    virtual void RequestModelLod();
    virtual void ResetGore();
    virtual bool SetTintMaskColors(void* node, void* tintBlock);

    void AddModelToScene(void* model);
    void OnModelActivated(int param_1);

    int pad0[(0x18 - 4) / 4];
    AnimModelLods* modelLods;
    void* field1C;
    char pad1[0x28 - 0x20];
    Math::VectorUA4f field28;
    char pad2[0x150 - 0x38];
    int ownerLodLevel;
    int currentLodLevel;
    unsigned int requestedLodMask;
    unsigned int unavailableLevels;
    ModelActivatedCallback modelActivatedCallback;
    void* modelActivatedCallbackArg;
};

// FUNCTION: 0x00A5D660
void AnimBase::OnModelActivated(int param_1)
{
    if (param_1 == 0) {
        AddModelToScene(modelLods->currentModel);
        ResetGore();
    }
    ModelActivatedCallback cb = modelActivatedCallback;
    currentLodLevel = ownerLodLevel;
    if (cb != 0) {
        cb(modelActivatedCallbackArg, param_1);
    }
    if (param_1 == 1) {
        Math::VectorUA4f local20(&field28);
        field28.Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(0.0f, 0.0f, 0.0f, -1.0f));
        SetColor(&local20);
        SetTintColor(&field1C, true);
    }
}
