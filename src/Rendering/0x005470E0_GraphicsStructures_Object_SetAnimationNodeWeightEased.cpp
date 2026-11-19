namespace Animation {
class ModelAnimationTree {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual bool SetWeightEased(const void* nodeName, float weight, float second);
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
    virtual bool SetAnimationNodeWeightEased(const void* treeName, const void* nodeName, float weight, float second);
};
}

namespace GraphicsStructures {
struct WStringStub {
    int unk0;
    int buf[4];
    int unk14;
    int cap;
};
}

// FUNCTION: 0x005470E0
bool GraphicsStructures::Object::SetAnimationNodeWeightEased(const void* treeName, const void* nodeName, float weight, float second)
{
    Animation::ModelAnimationTree* tree = (Animation::ModelAnimationTree*)FindAnimationTree(treeName);
    if (tree != 0) {
        const WStringStub* s = (const WStringStub*)nodeName;
        const void* name;
        if ((unsigned int)s->cap >= 8) {
            name = (const void*)s->buf[0];
        } else {
            name = (const void*)&s->buf[0];
        }
        return tree->SetWeightEased(name, weight, second);
    }
    return false;
}
