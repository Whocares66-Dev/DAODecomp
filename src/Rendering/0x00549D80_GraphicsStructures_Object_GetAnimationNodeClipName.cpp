// Candidate for 0x00549D80 GraphicsStructures::Object::GetAnimationNodeClipName.

namespace Animation {
class AnimationTree;
}

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    ~SynchSafePointer() { Release(); }
    void Release();
    void* GetDword_0x0();
private:
    int pad0[2];
};
}

namespace Animation {
class AnimationTree {
public:
    virtual ~AnimationTree();
    virtual void vf04();
    virtual Multithreading::SynchSafePointer<AnimationTree> GetSafePointer();
    void* GetNodeClipName(unsigned int index);
};

class ModelAnimationTree : public AnimationTree {
public:
    int FindEntryIndex(const void* nameKey);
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
    virtual Animation::AnimationTree* FindAnimationTree(void* treeName);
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
    virtual void* GetAnimationNodeClipName(void* treeName, void* nodeName);
};
}

// FUNCTION: 0x00549D80
void* GraphicsStructures::Object::GetAnimationNodeClipName(void* treeName, void* nodeName)
{
    void* result = 0;
    Animation::AnimationTree* tree = FindAnimationTree(treeName);
    if (tree != 0) {
        Multithreading::SynchSafePointer<Animation::AnimationTree> ptr = tree->GetSafePointer();
        void* nameKey;
        if (*(unsigned int*)((char*)nodeName + 0x18) >= 8)
            nameKey = *(void**)((char*)nodeName + 4);
        else
            nameKey = (char*)nodeName + 4;
        int index = ((Animation::ModelAnimationTree*)ptr.GetDword_0x0())->FindEntryIndex(nameKey);
        if (index != -1) {
            result = ((Animation::AnimationTree*)ptr.GetDword_0x0())->GetNodeClipName(index);
        }
    }
    return result;
}
