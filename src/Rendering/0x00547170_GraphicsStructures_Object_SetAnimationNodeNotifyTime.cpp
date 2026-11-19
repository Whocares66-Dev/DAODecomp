namespace Animation {
class ModelAnimationTree {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual bool SetNotifyTime(const void* nodeName, float time);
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
    virtual void* FindAnimationTree(const void* name);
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
    virtual bool SetAnimationNodeNotifyTime(const void* treeName, const void* nodeName, float time);
};
}

// FUNCTION: 0x00547170
bool GraphicsStructures::Object::SetAnimationNodeNotifyTime(const void* treeName, const void* nodeName, float time)
{
    bool result = false;
    Animation::ModelAnimationTree* tree = (Animation::ModelAnimationTree*)FindAnimationTree(treeName);
    if (tree != 0) {
        const unsigned int* s = (const unsigned int*)nodeName;
        const void* str;
        if (s[6] >= 8)
            str = (const void*)s[1];
        else
            str = (const void*)(s + 1);
        result = tree->SetNotifyTime(str, time);
    }
    return result;
}
