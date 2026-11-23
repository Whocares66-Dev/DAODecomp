#include <vector>
#include "Graphics/IRenderable.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatable.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
// Candidate for 0x00A676F0 AnimBaseWield::SetWeaponTrailsEnabled.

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
class IRenderableNode { public: virtual ~IRenderableNode(); int unk4[10]; };
}
namespace GraphicsStructures {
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

class RenderableNodeList : public ObjectNodeStorage::Array<Graphics::IRenderableNode*> {
public:
    RenderableNodeList(unsigned n) : ObjectNodeStorage::Array<Graphics::IRenderableNode*>(n) {}
    void resize(unsigned);
};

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
            GraphicsStructures::Object* weapon = reinterpret_cast<GraphicsStructures::Object*>(reinterpret_cast<char*>(w) - 8);
            if (weapon != 0) {
                static RenderableNodeList s_nodeList(0);
                s_nodeList.resize(0);
                Graphics::IBaseObject* host = reinterpret_cast<Graphics::IBaseObject*>(reinterpret_cast<char*>(weapon) + 8);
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
