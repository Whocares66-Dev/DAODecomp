namespace std {
struct wstring {
    int unk0;
    union {
        const wchar_t* ptr;
        wchar_t buf[8];
    };
    unsigned size;
    unsigned capacity;
};
}

namespace Animation {
class ModelAnimationTree {
public:
    virtual void vf00() = 0;
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void StopNode(const wchar_t* nodeName) = 0;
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
    virtual bool StopAnimationNode(const void* treeName, const std::wstring& nodeName);
};
}

// FUNCTION: 0x00546EB0
bool GraphicsStructures::Object::StopAnimationNode(const void* treeName, const std::wstring& nodeName)
{
    Animation::ModelAnimationTree* tree = FindAnimationTree(treeName);
    if (tree != 0) {
        const wchar_t* s = nodeName.capacity >= 8 ? nodeName.ptr : nodeName.buf;
        tree->StopNode(s);
    }
    return false;
}
