#include "ECBase/ECString.h"
#include <vector>
#include "Math/VectorUA4f.h"

class TintBlock {
public:
    ECBase::ECString name;
    Math::VectorUA4f colours[10];
};

namespace std {
template<> class vector<TintBlock, allocator<TintBlock> > {
    typedef TintBlock T;
public:
    int unk0;
    T* first;
    T* last;
    unsigned int size();
    static T s_default;
    __forceinline T* atChest(const volatile unsigned& i, unsigned offset) {
        if (first && i < static_cast<unsigned>(last - first))
            return reinterpret_cast<T*>(reinterpret_cast<char*>((T* volatile&)first) + offset);
        return &s_default;
    }
    __forceinline T* checked(unsigned i, unsigned offset) {
        unsigned count = first ? static_cast<unsigned>(last - first) : 0;
        if (i >= count)
            _invalid_parameter_noinfo();
        return reinterpret_cast<T*>(reinterpret_cast<char*>(first) + offset);
    }
    __forceinline T* at(unsigned i, unsigned offset) {
        unsigned n = first ? static_cast<unsigned>(last - first) : 0;
        if (i < n)
            return checked(i, offset);
        return &s_default;
    }
};
}

class MeshNode;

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
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual MeshNode* FindMesh(const ECBase::ECString& name);
};

class AnimModelLods {
public:
    char pad0[4];
    AnimModel* currentModel;
};

struct Vector3;
namespace Multithreading { template<class T> class SynchSafePointer; }

class AnimBase {
public:
    virtual ~AnimBase();
    virtual void AddToScene(void* scene);
    virtual void RemoveFromScene();
    virtual bool SetHeraldryMap(unsigned char index, void* texture);
    virtual bool SetTintMask(void* meshName, void* texture);
    virtual bool ApplyMaterialOverrides(std::vector<TintBlock>* overrides);
    virtual bool AddModelByName(ECBase::ECString* name, int flag);
    virtual void Unload();
    virtual void SetOpacity(float a, bool b);
    virtual void SetTintColor(const Vector3* color, bool skipCompare);
    virtual void SetColorAlpha(float a);
    virtual void SetColor(void* vec4);
    virtual void ForwardModel134(int arg);
    virtual unsigned int GetModelStateBits();
    virtual bool SetFlaggedMeshValue(int value);
    virtual void ForwardModel37(unsigned int param_1);
    virtual void UpdateModelLoads();
    virtual bool LodLevelFromBand(int level, int band);
    virtual void ReleaseModelLod();
    virtual void SetModelFlags(unsigned bits);
    virtual void ClearModelFlags(unsigned bits);
    virtual bool SetWeaponTrailsEnabled(bool enabled);
    virtual bool PlayAnimationById(unsigned int animId, float speed, float startOffset, float weight, float blend, void* treeName, bool startRootMotion);
    virtual bool PlayAnimationByName(void* name, void* treeName, float speed, float startOffset, float weight, float blend);
    virtual bool StopAnimationById(int id);
    virtual bool StopAnimation(ECBase::ECString& clip, const ECBase::ECString* tree);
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
    virtual bool AddTreeResource(Multithreading::SynchSafePointer<int> treeRef);
    virtual bool RemoveTree(void* tree, unsigned int flags);
    virtual bool RemoveAllTrees();
    virtual void RequestModelLod();
    virtual bool ResetGore();
    virtual bool SetTintMaskColors(MeshNode* node, const TintBlock& tintBlock);

    int pad0[(0x18 - 4) / 4];
    AnimModelLods* modelLods;
};

// FUNCTION: 0x00A5DEC0
bool AnimBase::ApplyMaterialOverrides(std::vector<TintBlock>* overrides)
{
    // The startup initializer constructs ArmorM1, RobeM1 and ClothesM1 in this storage.
    __declspec(align(4)) static unsigned char s_chestNodeNames[3][sizeof(ECBase::ECString)];
    if (modelLods->currentModel != 0) {
        std::vector<TintBlock>* vec = overrides;
        unsigned int i = 0;
        if (i < vec->size()) {
            unsigned offset = 0;
            do {
                TintBlock* block = vec->at(i, offset);
                bool chest = block->name == L"<chest>";
                if (chest) {
                    const ECBase::ECString* name = reinterpret_cast<const ECBase::ECString*>(s_chestNodeNames);
                    for (unsigned nameOffset = 0; nameOffset < sizeof(s_chestNodeNames);
                         nameOffset += sizeof(*name), ++name) {
                        MeshNode* node = modelLods->currentModel->FindMesh(*name);
                        if (node != 0) {
                            TintBlock* tint = vec->atChest(i, offset);
                            SetTintMaskColors(node, *tint);
                            break;
                        }
                    }
                } else {
                    AnimModel* model = modelLods->currentModel;
                    const TintBlock& tint = *vec->at(i, offset);
                    MeshNode* node = model->FindMesh(tint.name);
                    if (node != 0) {
                        TintBlock* tint = vec->at(i, offset);
                        SetTintMaskColors(node, *tint);
                    }
                }
                offset += sizeof(TintBlock);
                i++;
            } while (i < vec->size());
        }
    }
    return true;
}


