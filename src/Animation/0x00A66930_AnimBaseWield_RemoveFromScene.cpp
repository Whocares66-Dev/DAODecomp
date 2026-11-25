// Candidate for 0x00A66930 AnimBaseWield::RemoveFromScene. Check: python tools/daocheck.py <this file>

#include "AnimBase.h"


class AnimBaseWield : public AnimBase {
public:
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
};

// FUNCTION: 0x00A66930
void AnimBaseWield::RemoveFromScene()
{
    RemoveWeaponsFromScene();
    AnimBase::RemoveFromScene();
}
