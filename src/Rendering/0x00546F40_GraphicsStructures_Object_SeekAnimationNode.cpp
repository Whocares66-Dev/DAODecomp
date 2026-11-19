namespace Animation {
class ModelAnimationTree {
public:
    virtual ~ModelAnimationTree();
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
    virtual bool SetSpeed(const void* nodeName, float speed);
    virtual bool SeekNode(const void* nodeName, float time, int flag);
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
    virtual bool SetAnimationNodeSpeed(const void* treeName, const void* nodeName, float speed);
    virtual void SetAnimationScale();
    virtual void SetAnimationScaleVector();
    virtual void GetAnimationScaleVector();
    virtual bool SeekAnimationNode(const void* treeName, const void* nodeName, float time, int flag);
};
}

// FUNCTION: 0x00546F40
bool GraphicsStructures::Object::SeekAnimationNode(const void* treeName, const void* nodeName, float time, int flag)
{
    Animation::ModelAnimationTree* tree = FindAnimationTree(treeName);
    if (tree != 0) {
        const char* name = *(unsigned int*)((char*)nodeName + 0x18) >= 8
            ? *(const char**)((char*)nodeName + 4)
            : (const char*)nodeName + 4;
        return tree->SeekNode(name, time, flag);
    }
    return false;
}
