#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatable.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
// Candidate for 0x00A676F0 AnimBaseWield::SetWeaponTrailsEnabled.

namespace Graphics { class IRenderableNode; }
namespace std {
template<class T>
class vector {
public:
    vector(unsigned int count);
    ~vector();
    void resize(unsigned int newSize);
    __forceinline unsigned size() const {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    __forceinline T& vec_at(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (first == 0 || !(i < size())) return s_default;
        return vec_at(i);
    }
    static T s_default;
    int unk0;
    T* first;
    T* last;
    T* end;
};
}

namespace Graphics {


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
    virtual void GetNodesOfKind(int id, void* list);
};
}

namespace Graphics { class IRenderableNode { public: virtual ~IRenderableNode(); int unk4[10]; }; }
namespace GraphicsStructures {
class Object : public Graphics::IAnimatable, public Graphics::IRenderable, public Graphics::IBaseObject {};
class ObjectNode { public: virtual ~ObjectNode(); int unk4[0x17c/4]; };
struct ObjectNodeWeapontrail : public ObjectNode, public Graphics::IRenderableNode {
    float length;
    void* segments;
    int unk1B4;
    int unk1B8;
    int segmentCount;
    bool enabled;
    bool resetPending;
    bool fading;
    bool curved;
    int unk1C4[4];
    float fadeProgress;
};
}

class AnimBase {
public:
    virtual ~AnimBase();
    char pad0[0xC];
    unsigned char flags;
    char pad1[3];
    void* sceneInstance;
};

class AnimBaseWield : public AnimBase {
public:
    virtual void SetWeaponTrailsEnabled(bool enabled);
    Graphics::IBaseObject* GetWeapon(int slot);
};

// FUNCTION: 0x00A676F0
void AnimBaseWield::SetWeaponTrailsEnabled(bool enabled)
{
    int slot = 3;
    do {
        Graphics::IBaseObject* w = GetWeapon(slot);
        if (w != 0) {
            GraphicsStructures::Object* weapon = static_cast<GraphicsStructures::Object*>(w);
            if (weapon != 0) {
                static std::vector<Graphics::IRenderableNode*> s_nodeList(0);
                s_nodeList.resize(0);
                Graphics::IBaseObject* host = weapon;
                host->GetNodesOfKind(0x15, &s_nodeList);
                for (unsigned j = 0; j < s_nodeList.size(); ++j) {
                    Graphics::IRenderableNode* elem = s_nodeList[j];
                    GraphicsStructures::ObjectNodeWeapontrail* n = static_cast<GraphicsStructures::ObjectNodeWeapontrail*>(elem);
                    if (n->enabled != enabled) {
                        n->curved = true;
                        n->enabled = enabled;
                        n->resetPending = enabled;
                        bool disabled = !enabled;
                        n->fading = disabled;
                        if (disabled) {
                            n->fadeProgress = 0.0f;
                        }
                    }
                }
            }
        }
        ++slot;
    } while (slot < 5);
}
