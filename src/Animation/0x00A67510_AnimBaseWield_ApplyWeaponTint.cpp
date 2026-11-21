extern "C" void __cdecl _invalid_parameter_noinfo();
namespace PtrVector_AtOrDefault { extern void* s_default; }
namespace std {
template<class T>
class vector {
public:
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int unk0;
    T* first;
    T* last;
    T* end;

    __forceinline unsigned size() const {
        return first == 0 ? 0u : (unsigned)(last - first);
    }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T* AtOrDefault(unsigned i) {
        if (i < size()) return &(*this)[i];
        return (T*)&PtrVector_AtOrDefault::s_default;
    }
};
}

namespace Graphics {
class IRenderableNode;
class IBaseObject {
public:
    virtual ~IBaseObject();
    virtual void GetMemoryFootprint();
    virtual void vf08();
    virtual void GetModelName();
    virtual void SetPlace();
    virtual void SetPlaceXYZ();
    virtual void SetPlaceTeleport();
    virtual void SetOrientation();
    virtual void SetTextureVariant();
    virtual void GetTexturedMeshNames();
    virtual void SetLightmapOnMeshNodes();
    virtual void ApplyLightmapRecords();
    virtual void vfunction12();
    virtual void GetPlace();
    virtual void GetOrientation();
    virtual void vf3C();
    virtual void vf40();
    virtual void IsInScene();
    virtual void AsAnimatable();
    virtual void AsAnimatable() const;
    virtual void AsSimulatable();
    virtual void AsSimulatable() const;
    virtual void AsRenderable();
    virtual void AsRenderable() const;
    virtual void AsFaceAnimatable();
    virtual void GetSingleMeshInterface();
    virtual void GetNodesOfKind(int id, std::vector<IRenderableNode*>* list);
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
    virtual bool SetTintMaskColors(Graphics::IRenderableNode* node, void* tintBlock);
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
    Graphics::IBaseObject* GetWeapon(int slot);
    bool ApplyWeaponTint(void* tint, unsigned char slot);
};

// FUNCTION: 0x00A67510
bool AnimBaseWield::ApplyWeaponTint(void* tint, unsigned char slot)
{
    if ((unsigned char)(slot - 3) <= 1) {
        Graphics::IBaseObject* weapon = GetWeapon((int)slot);
        if (weapon != 0) {
            std::vector<Graphics::IRenderableNode*> list(0);
            weapon->GetNodesOfKind(1, &list);
            for (unsigned int i = 0; i < (list.first == 0 ? 0u : (unsigned int)(list.last - list.first)); ++i) {
                SetTintMaskColors(*list.AtOrDefault(i), tint);
            }
        }
    }
    return true;
}

