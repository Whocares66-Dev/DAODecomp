#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

extern char DAT_00adef14[];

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
    virtual void SetTintColor();
    virtual void SetColorAlpha(float a);
    virtual void SetColor(void* vec4);
    virtual void ForwardModel134();
    virtual unsigned int GetModelStateBits();
    virtual void SetFlaggedMeshValue();
    virtual void ForwardModel37();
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
    virtual void ForwardAnimatable30();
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
    int pad0[(0x120 - 4) / 4];
    ECBase::ECString currentAnimName;
    int currentAnimId;
    int nextAnimId;
    int previousAnimId;
    float speed;
    float blend;
    int pad1[(0x1D0 - 0x150) / 4];
    ECBase::ECString previousRootTree;
    ECBase::ECString currentRootTree;
};

// FUNCTION: 0x00A5C900
void AnimBase::StopAll()
{
    StopAnimationById(previousAnimId);
    StopAnimationById(currentAnimId);
    speed = 0.0f;
    blend = 0.0f;
    currentAnimId = 0;
    previousAnimId = 0;
    nextAnimId = 1;
    currentAnimName.Assign(DAT_00adef14);
    previousRootTree.Assign(DAT_00adef14);
    currentRootTree.Assign(DAT_00adef14);
}
