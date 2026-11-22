#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics { class MaterialObjectInstance; }

namespace ECBase {


template<class T>
class ECDynArray {
public:
    static T s_default;
    T* first;
    T* last;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    __forceinline T& ElementAt(unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    __forceinline T& operator[](unsigned i) {
        if (i < size()) return ElementAt(i);
        return s_default;
    }

};
}

namespace GraphicsStructures {
class ObjectNode;

class ObjectNode {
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
    virtual ECBase::ECString* GetName();
public:
    int pad0[4];
    ECBase::ECDynArray<ObjectNode*> children;
    int childrenPad[2];
    int pad1[(0x150 - 0x24) / 4];
    Graphics::MaterialObjectInstance* materialInstance;
};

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
    virtual Graphics::MaterialObjectInstance* FindMaterialInstanceByNodeName(ObjectNode* node, const ECBase::ECString& nodeName);
private:
    int pad0[0x54 / 4];
    ObjectNode* rootNode;
};
}

// FUNCTION: 0x005469C0
Graphics::MaterialObjectInstance* GraphicsStructures::Object::FindMaterialInstanceByNodeName(ObjectNode* node, const ECBase::ECString& nodeName)
{
    if (node != 0) {
        if (node->GetName()->operator==(nodeName)) {
            return node->materialInstance;
        }
        if (node->children.size() != 0) {
            for (unsigned i = 0;; ++i) {
                if (!(i < node->children.size())) {
                    break;
                }
                Graphics::MaterialObjectInstance* r = this->FindMaterialInstanceByNodeName(node->children[i], nodeName);
                if (r != 0) {
                    return r;
                }
            }
        }
    }
    return 0;
}
