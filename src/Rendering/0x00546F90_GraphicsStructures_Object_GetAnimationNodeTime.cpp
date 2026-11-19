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
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual float GetNodeTime(const void* nodeName);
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
    virtual Animation::ModelAnimationTree* FindAnimationTree(const void* treeName);
    virtual void AddAnimationTree();
    virtual void RemoveAnimationTree();
    virtual void PlayAnimationNode();
    virtual void StopAnimationNode();
    virtual void SetAnimationNodeSpeed();
    virtual void SetAnimationScale();
    virtual void SetAnimationScaleVector();
    virtual void GetAnimationScaleVector();
    virtual void SeekAnimationNode();
    virtual float GetAnimationNodeTime(const void* treeName, const void* nodeName);
private:
    int pad0[0x10 / 4];
};
}

// FUNCTION: 0x00546F90
float GraphicsStructures::Object::GetAnimationNodeTime(const void* treeName, const void* nodeName)
{
    float result = 0.0f;
    Animation::ModelAnimationTree* tree = FindAnimationTree(treeName);
    if (tree != 0) {
        const int* s = (const int*)nodeName;
        const void* data;
        if ((unsigned int)s[6] >= 8)
            data = (const void*)s[1];
        else
            data = (const void*)(s + 1);
        result = tree->GetNodeTime(data);
    }
    return result;
}
