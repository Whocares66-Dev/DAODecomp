namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
private:
    int pad[7];
};

template<class T> class vector {
public:
    void push_back(const T& v);
private:
    int pad[4];
};
}

namespace GraphicsStructures { class Object; }

namespace Stub {
void* GetDword_0x0();
}

namespace Animation {
class ModelAnimationTree {
public:
    int pad0;
    GraphicsStructures::Object* owner;
};

class AnimationTree {
public:
    virtual ModelAnimationTree* CreateInstance();
private:
    int pad0[4];
public:
    const wchar_t* name;
};
}

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    void Release();
    void* Get();
    ~SynchSafePointer() { Release(); }
    T* ptr;
    unsigned char flag;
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
    virtual Animation::ModelAnimationTree* FindAnimationTree(const std::wstring& name);
    virtual bool AddAnimationTree(Multithreading::SynchSafePointer<Animation::AnimationTree> animationTree);
    __forceinline bool HasTree(const wchar_t* key) { std::wstring name(key); return FindAnimationTree(name) != 0; }
private:
    int pad0[(0x17c - 4) / 4];
    std::vector<unsigned int> animationTrees;
};
}

// FUNCTION: 0x0054D230
bool GraphicsStructures::Object::AddAnimationTree(Multithreading::SynchSafePointer<Animation::AnimationTree> animationTree)
{
    if (animationTree.ptr == 0) {
        return false;
    }
    Animation::AnimationTree* factory = (Animation::AnimationTree*)animationTree.Get();
    bool exists = HasTree(factory->name);
    if (!exists) {
        Animation::ModelAnimationTree* tree = factory->CreateInstance();
        tree->owner = this;
        unsigned int handle = (unsigned int)tree;
        animationTrees.push_back(handle);
    }
    return true;
}

