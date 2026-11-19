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
    virtual float GetWeightByName(const wchar_t* nodeName);
};
}

namespace std {
struct wstring {
    const wchar_t* c_str() const { return _Myres >= 8 ? _Ptr : _Buf; }
    int _Proxy;
    union { wchar_t* _Ptr; wchar_t _Buf[8]; };
    unsigned _Mysize;
    unsigned _Myres;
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
    virtual void GetAnimationNodeTime();
    virtual void PlayAnimationNodes();
    virtual void StopAnimationNodes();
    virtual void SetAnimationNodeWeight();
    virtual void SetAnimationNodeWeightEased();
    virtual void SetAnimationNodeWeightCurve();
    float GetAnimationNodeWeight(const void* treeName, const std::wstring& nodeName);
};
}

// FUNCTION: 0x005471C0
float GraphicsStructures::Object::GetAnimationNodeWeight(const void* treeName, const std::wstring& nodeName)
{
    Animation::ModelAnimationTree* tree = FindAnimationTree(treeName);
    if (tree) {
        return tree->GetWeightByName(nodeName.c_str());
    }
    return 0.0f;
}
