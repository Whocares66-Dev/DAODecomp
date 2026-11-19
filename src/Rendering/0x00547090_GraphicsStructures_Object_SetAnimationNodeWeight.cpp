namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t inlineBuf[8];
        wchar_t* heapPtr;
    };
    int length;
    unsigned int capacity;
};
}

namespace Animation {
class ModelAnimationTree {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual bool SetNodeWeight(const wchar_t* nodeName, float weight, float second);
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
    virtual bool SetAnimationNodeWeight(const void* treeName, const std::wstring& nodeName, float weight, float second);
};
}

// FUNCTION: 0x00547090
bool GraphicsStructures::Object::SetAnimationNodeWeight(const void* treeName, const std::wstring& nodeName, float weight, float second)
{
    Animation::ModelAnimationTree* tree = (Animation::ModelAnimationTree*)FindAnimationTree(treeName);
    if (tree != 0) {
        const wchar_t* name = nodeName.capacity >= 8 ? nodeName.heapPtr : nodeName.inlineBuf;
        return tree->SetNodeWeight(name, weight, second);
    }
    return false;
}
