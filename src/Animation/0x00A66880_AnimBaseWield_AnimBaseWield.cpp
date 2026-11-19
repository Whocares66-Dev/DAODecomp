// Candidate for 0x00A66880 AnimBaseWield::AnimBaseWield.

void* operator_new(unsigned int size);

class AnimModelLods {
public:
    AnimModelLods(void* owner);
    char pad0[0xc8];
};

class AnimBase {
public:
    AnimBase();
    virtual ~AnimBase();
    virtual void AddToScene(void* scene);
    virtual void RemoveFromScene();
    virtual bool SetHeraldryMap(unsigned char index, void* texture);
    virtual bool SetTintMask(void* meshName, void* texture);
    virtual bool ApplyMaterialOverrides(void* overrides);
    virtual bool AddModelByName(void* name, int flag);
    virtual void Unload();
    virtual void SetOpacity(float a, int b);
    virtual void SetTintColor();
    virtual void SetColorAlpha(float a);
    virtual void SetColor(void* vec4);
    virtual void ForwardModel134();
    virtual unsigned int GetModelStateBits();
    virtual bool SetFlaggedMeshValue(int v);
    virtual void ForwardModel37();
    virtual void UpdateModelLoads();
    virtual void LodLevelFromBand();
    virtual void ReleaseModelLod(int lod);
    virtual void SetModelFlags(unsigned int bits);
    virtual void ClearModelFlags(unsigned int bits);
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
    virtual void ForwardAnimatable30();
    virtual void SetModelVisibleFlag();
    virtual bool SetBlendCurve(void* name, void* curve, bool fadeIn, void* treeName);
    virtual bool SetWeight(void* name, float weight, float blend, void* treeName);
    virtual bool AddTree(void* tree, unsigned int flags);
    virtual bool AddTreeResource(unsigned long long treeRef);
    virtual bool RemoveTree(void* tree, unsigned int flags);
    virtual bool RemoveAllTrees();
    virtual void RequestModelLod(int lod, bool keep, bool async);
    virtual void ResetGore();
    virtual bool SetTintMaskColors(void* node, void* tintBlock);
    char pad0[0xC];
    unsigned char flags;
    char pad1[3];
    void* sceneInstance;
    char pad2[0x230 - 0x18];
};

class AnimBaseWield : public AnimBase {
public:
    AnimBaseWield();
    virtual void RemoveWeaponsFromScene();
    virtual ~AnimBaseWield();
    virtual void AddToScene(void* scene);
    virtual void RemoveFromScene();
    virtual void Unload();
    virtual void SetOpacity(float alpha, int flag);
    virtual void SetTintColor();
    virtual void SetColorAlpha(float a);
    virtual void SetColor(void* colour);
    virtual unsigned int GetModelStateBits();
    virtual bool SetFlaggedMeshValue(int v);
    virtual void ForwardModel37();
    virtual void UpdateModelLoads();
    virtual void LodLevelFromBand();
    virtual void ReleaseModelLod(int lod);
    virtual void SetModelFlags(unsigned int bits);
    virtual void ClearModelFlags(unsigned int bits);
    virtual bool SetWeaponTrailsEnabled(bool enabled);
    virtual void SetModelVisibleFlag();
    virtual void RequestModelLod(int lod, bool keep, bool async);
    AnimModelLods* weaponLods[2];
    int weaponAttachIndex[2];
};

// FUNCTION: 0x00A66880
AnimBaseWield::AnimBaseWield() : AnimBase()
{
    flags = flags | 2;
    for (int i = 0; i < 2; ++i) {
        weaponLods[i] = new AnimModelLods(this);
        weaponAttachIndex[i] = -1;
    }
}
