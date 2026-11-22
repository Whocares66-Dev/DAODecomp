// ObjectNode.h carries partial declarations for its dependencies. Scope those
// names to the node header so Object and ECString retain their full interfaces.
#define std ObjectNodeStd
#define ECString ObjectNodeStringLayout
#define Object ObjectNodeOwnerLayout
#include "GraphicsStructures/ObjectNode.h"
#undef Object
#undef ECString
#undef std

#define __PLACEMENT_NEW_INLINE
#define _interlockedbittestandset _winnt_interlockedbittestandset
#define _interlockedbittestandreset _winnt_interlockedbittestandreset
#include "ECBase/ECString.h"
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#undef __PLACEMENT_NEW_INLINE
namespace Core {
template<class T> struct VectorAtOrDefault {
    static T s_default;
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC();
    virtual void vfE0(); virtual void vfE4(); virtual void vfE8(); virtual void vfEC();
    virtual void vfF0(); virtual void vfF4();
    virtual bool IsGameRenderingEnabled();
};

}
extern Eclipse::IGraphicsInternal* g_graphics;

static __forceinline void*& AtOrDefault(ECBase::ECDynArray<GraphicsStructures::ObjectNode*>& v, unsigned index, GraphicsStructures::ObjectNode** data)
{
    if (index < v.size()) return (void*&)data[index];
    return Core::VectorAtOrDefault<void*>::s_default;
}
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
        AtOrDefault(boneNodes, index, boneNodes.first) = node;
}
