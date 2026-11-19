namespace Animation {
class ModelAnimationTree {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual bool SetWeightCurve(const void* nodeName, unsigned int a, unsigned int b);
};
}

namespace GraphicsStructures {
class Object {
public:
    virtual ~Object();
    virtual void vfunction1();
    virtual void GetAnimationTask();
    virtual void UpdateAnimationNow();
    virtual void FindNodeByName();
    virtual void* FindAnimationTree(const void* treeName);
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
    virtual bool SetAnimationNodeWeightCurve(const void* treeName, const void* nodeName, unsigned int a, unsigned int b);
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
    virtual void FindMaterialInstanceByNodeName(void* node, void* argument);
private:
    int pad0[0x54 / 4];
};
}

// FUNCTION: 0x00547130
bool GraphicsStructures::Object::SetAnimationNodeWeightCurve(const void* treeName, const void* nodeName, unsigned int a, unsigned int b)
{
    Animation::ModelAnimationTree* tree = (Animation::ModelAnimationTree*)FindAnimationTree(treeName);
    if (tree != 0) {
        const char* nb = (const char*)nodeName;
        const void* name;
        if (*(const unsigned int*)(nb + 0x18) >= 8) {
            name = *(const void* const*)(nb + 4);
        } else {
            name = nb + 4;
        }
        return tree->SetWeightCurve(name, a, b);
    }
    return false;
}
