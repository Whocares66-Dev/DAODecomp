struct AnimModelLods {
    int pad0;
    void* currentModel;
};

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
    int pad0[(0x18 - 4) / 4];
    AnimModelLods* modelLods;
};

namespace GdaTables {
    void* __cdecl GetAnimName(int id, bool* out);
}

// FUNCTION: 0x00A5D2E0
bool AnimBase::StopAnimationById(int id)
{
    bool flag = false;
    void* clip;
    if (id == 0) {
        return false;
    }
    clip = GdaTables::GetAnimName(id, &flag);
    bool result = flag;
    if (modelLods->currentModel != 0 && result == true) {
        result = StopAnimation(clip, 0);
    }
    return result;
}
