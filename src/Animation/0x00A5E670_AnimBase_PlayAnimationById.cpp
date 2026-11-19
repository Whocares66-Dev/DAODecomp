class GdaTables {
public:
    static void* GetAnimName(unsigned int id, bool* found);
};

class RootMotion {
public:
    void Start(void* clip, void* position, void* orientation, float rate);
};

__declspec(align(16)) struct AnimBuf16 {
    int a, b, c, d;
};

struct AnimBuf28 {
    int a, b, c, d;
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

    void* GetNodeById(unsigned int id);
    void* GetOrientation(void* outQuat);
    void* GetPosition(void* outPosition);

    char pad0[0x80 - 4];
    RootMotion rootMotion;
};

// FUNCTION: 0x00A5E670
bool AnimBase::PlayAnimationById(unsigned int animId, float speed, float startOffset, float weight, float blend, void* treeName, bool startRootMotion)
{
    AnimBuf16 orientBuf;
    AnimBuf28 posBuf;
    bool found = false;
    if (animId == 0) {
        return false;
    }
    void* name = GdaTables::GetAnimName(animId, &found);
    if (found) {
        found = PlayAnimationByName(name, treeName, speed, startOffset, weight, blend);
        if (startRootMotion && found) {
            void* node = GetNodeById(animId);
            rootMotion.Start(node, GetPosition(&posBuf), GetOrientation(&orientBuf), speed);
        }
    }
    return found;
}
