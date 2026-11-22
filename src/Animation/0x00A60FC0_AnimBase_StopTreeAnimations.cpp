#include "Animation/AnimationTree.h"

namespace std {

class wstring {
public:
    int a[3]; wchar_t pad[8];
    wstring(const wchar_t* s);
    wstring(const char* s);
    wstring(const wstring& s);
    ~wstring();
    wstring& append(const wstring& right);
    bool FUN_004C0F10(const wstring& s, int mode);
};
}

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    T* target; int unk4;
    T* operator->() const;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace Animation {

class AnimationManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual Multithreading::SynchSafePointer<AnimationTree> FindTree(std::wstring* name);
    static AnimationManager* Get();
};
}

class AnimModelPart;

class AnimModel {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual AnimModelPart* vf4C();
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModel* currentModel;
};

class AnimBase {
public:
    char pad0[0x14];
    AnimModelLods* modelLods;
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

    void StopTreeAnimations(const std::wstring& tree);
    virtual bool StopAnimation(const std::wstring& clip, const std::wstring& tree);
};

// FUNCTION: 0x00A60FC0
void AnimBase::StopTreeAnimations(const std::wstring& tree)
{
    AnimModel* model = modelLods->currentModel;
    if (!(model ? model->vf4C() : 0)) return;
    std::wstring treeName(tree);
    if (!treeName.FUN_004C0F10(L".anb", 4) &&
        !treeName.FUN_004C0F10(L".cub", 4) &&
        !treeName.FUN_004C0F10(L".dlb", 4)) {
        treeName.append(".anb");
    }
    Animation::AnimationManager* mgr = Animation::AnimationManager::Get();
    Multithreading::SynchSafePointer<Animation::AnimationTree> found = mgr->FindTree(&treeName);
    if (found.target != 0) {
        std::vector<unsigned int> nodes(0);
        found->GetNodesWithClips(nodes);
        for (unsigned int i = 0; i < nodes.size(); ++i) {
            StopAnimation((const wchar_t*)nodes[i], tree);
        }
    }
}
