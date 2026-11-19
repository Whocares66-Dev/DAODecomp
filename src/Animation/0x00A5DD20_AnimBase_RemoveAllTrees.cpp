#include <windows.h>

namespace std {
    class wstring {
    public:
        int pad[7];
        wstring(const wchar_t* s);
        ~wstring();
    };

    class wstringVector {
    public:
        wstring* first;
        wstring* last;
        wstring* end;
        unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
        wstring& operator[](unsigned int i) { return first[i]; }
    };
}

namespace ECBase {
    class ECString {
    public:
        int pad[7];
    };
    template<class T> class ECDynArray {
    public:
        static ECDynArray s_default;
    };
}

namespace Multithreading {
    class ScopedLock {
    public:
        int pad[2];
        ScopedLock(void* mutex, bool lockNow);
        ~ScopedLock();
    };
}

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
    virtual void SetTintColor(void* color, bool skipCompare);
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

    void ReleaseTransitionMap();

    char pad0[0x64];
    std::wstringVector treeNames;
    char pad1[0xF4 - 0x74];
    int mutex[8];
};

// FUNCTION: 0x00A5DD20
bool AnimBase::RemoveAllTrees()
{
    bool result = true;
    Multithreading::ScopedLock lock(&mutex, true);
    int index = treeNames.size() - 1;
    if (index >= 0) {
        do {
            void* tree;
            if ((unsigned int)index < treeNames.size()) {
                tree = &treeNames[index];
            } else {
                tree = &ECBase::ECDynArray<ECBase::ECString>::s_default;
            }
            result = result & this->RemoveTree(tree, 5);
            --index;
        } while (index >= 0);
    }
    ReleaseTransitionMap();
    return result;
}
