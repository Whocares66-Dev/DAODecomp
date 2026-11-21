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
    virtual bool StopNode(const wchar_t* nodeName);
};
}

namespace ECBase {
struct ECString {
    int pad0;
    union { const wchar_t* ptr; wchar_t buf[8]; };
    unsigned length;
    unsigned capacity;
};

template<class T> class ECDynArray {
public:
    int pad0;
    T* volatile first;
    T* last;
    int pad1;
    static T s_default;
    unsigned size() const { T* p = first; return p == 0 ? 0 : (unsigned)(last - p); }
    __forceinline unsigned sizeFrom(T* p) const { return p == 0 ? 0 : (unsigned)(last-p); }
    const T& operator[](unsigned i) const {
        T* p = first;
        if (p == 0 || i >= sizeFrom(p)) {
            return s_default;
        }
        return first[i];
    }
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
    virtual bool StopAnimationNodes(const void* treeName, const ECBase::ECDynArray<ECBase::ECString>* nodeNames);
};
}

// FUNCTION: 0x00546FD0
bool GraphicsStructures::Object::StopAnimationNodes(const void* treeName, const ECBase::ECDynArray<ECBase::ECString>* nodeNames)
{
    Animation::ModelAnimationTree* tree = FindAnimationTree(treeName);
    if (tree != 0) {
        bool result = true;
        unsigned count = nodeNames->size();
        for (unsigned i = 0; i < count; ++i) {
            const ECBase::ECString& s = (*nodeNames)[i];
            bool ok = tree->StopNode(s.capacity >= 8 ? s.ptr : s.buf);
            result = result & ok;
        }
        return result;
    }
    return false;
}

