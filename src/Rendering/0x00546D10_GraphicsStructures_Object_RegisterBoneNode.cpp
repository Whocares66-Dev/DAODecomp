// ObjectNode.h carries partial declarations for its dependencies. Scope those
// names to the node header so Object and ECString retain their full interfaces.
#define Object ObjectNodeOwnerLayout
#include "GraphicsStructures/ObjectNode.h"
#undef Object

#define _interlockedbittestandset _winnt_interlockedbittestandset
#define _interlockedbittestandreset _winnt_interlockedbittestandreset
#include "ECBase/ECString.h"
#undef _interlockedbittestandreset
#undef _interlockedbittestandset

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

namespace GraphicsStructures {
class Object {
public:
    virtual ~Object();
    virtual void vfunction1();
    virtual void GetAnimationTask();
    virtual void UpdateAnimationNow();
    virtual void FindNodeByName();
    virtual void FindAnimationTree();
    virtual void AddAnimationTree();
    virtual void RemoveAnimationTree();
    virtual void PlayAnimationNode();
    virtual void StopAnimationNode();
    virtual void SetAnimationNodeSpeed();
    virtual void SetAnimationScale();
    virtual void SetAnimationScaleVector();
    virtual void GetAnimationScaleVector();
    virtual void SeekAnimationNode();
    virtual void GetAnimationNodeTime();
    virtual void PlayAnimationNodes();
    virtual void StopAnimationNodes();
    virtual void SetAnimationNodeWeight();
    virtual void SetAnimationNodeWeightEased();
    virtual void SetAnimationNodeWeightCurve();
    virtual void GetAnimationNodeWeight();
    virtual void SetAnimationNodeNotifyTime();
    virtual void GetAnimationNodeClipName();
    virtual void RemoveAllAnimationTrees();
    virtual void UpdatePhase();
    virtual void* GetCurrentScene();
    virtual void GetClipLength();
    virtual void IsAnimationNodeAdditive();
    virtual void IsAnimationNodeOverride();
    virtual bool IsAnimationNodeLooping(const void* clipName, const void* treeName);
    virtual void vf7C();
    virtual void HasAnimationNode();
    virtual void AddDependent();
    virtual void RemoveDependent();
    virtual void SetApplyAnimationTrees();
    virtual void SetAnimationSpeed();
    virtual void IsVisible();
    virtual void TakeNewOrSwappedFlag();
    virtual void ResetHeadBaseNodeToRest();
    virtual void CountPlayingAnimationEntries();
    virtual void GetScene();
    virtual void SetScene();
    virtual void vfAC();
    virtual void FindMaterialInstanceFromRoot(void* argument);
    virtual void FindMaterialInstancesByName();
    virtual void ShowBoundsBox();
    virtual void GetBoundingShapeObjects();
    virtual void UpdateControllers();
    virtual void BuildClipLists();
    virtual void UpdateTreeWeights();
    virtual void UpdateAnimationControllers();
    virtual void UpdateBoundsBoxAndExports();
    virtual void SetByte_0xEF();
    virtual void GetModelNameCopy();
    virtual void GetByte_0xEF();
    virtual void vfE0();
    virtual void GetMorphSafePointer();
    virtual void CacheSoundMaterial();
    virtual const void* GetHeadBaseNodeName();
    virtual const void* GetNeckNodeName();
    virtual void GetMouthBaseNodeName();
    virtual void IntersectTriggerSegment();
    virtual void FindMaterialInstanceByNodeName(ObjectNode* node, void* argument);

    void RegisterBoneNode(int index, ObjectNode* node);

    static ECBase::ECString s_rootBoneName;

private:
    int pad0[(0x80 - 4) / 4];
    ECBase::ECDynArray<ObjectNode*> boneNodes;
    int pad2[(0xE4 - 0x90) / 4];
    int headBaseNodeIndex;
    ObjectNode* trackedNode;
};
}

// FUNCTION: 0x00546D10
void GraphicsStructures::Object::RegisterBoneNode(int index, ObjectNode* node)
{
    ECBase::ECString* name = reinterpret_cast<ECBase::ECString*>(node->GetName());
    if (headBaseNodeIndex == -1) {
        bool eq = name->operator==(*(const ECBase::ECString*)GetHeadBaseNodeName());
        if (eq) {
            headBaseNodeIndex = index;
            goto done;
        }
    }
    if (trackedNode == 0 && g_graphics != 0) {
        if (g_graphics->IsGameRenderingEnabled()) {
            if (name->EqualsNoCase(&s_rootBoneName)) {
                trackedNode = node;
            }
        }
    }
done:
    if (index != -1 && (unsigned)index < boneNodes.size())
        boneNodes[index] = node;
}
