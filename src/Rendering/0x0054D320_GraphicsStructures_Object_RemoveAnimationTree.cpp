extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Animation {
class ModelAnimationTree {
public:
    virtual ~ModelAnimationTree() {}
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void RemoveAtSwap(unsigned int index);
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T& At(unsigned int index) {
        if (index < size()) {
            return (*this)[index];
        }
        return s_default;
    }
    static T s_default;
    int unk0;
    T* first;
    T* last;
    T* end;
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
    virtual void FindAnimationTree();
    virtual void AddAnimationTree();
    virtual bool RemoveAnimationTree(const void* name);
    int FindAnimationTreeIndex(const void* name);
private:
    int pad0[(0x17c - 4) / 4];
    ECBase::ECDynArray<void*> animationTrees;
};
}

template <class T>
__forceinline T* ElementOrDefault(ECBase::ECDynArray<T>* arr, int index)
{
    T* p = arr->first;
    int count = ((int)arr->last - (int)p) >> 2;
    if (p == 0 || (unsigned int)index >= (unsigned int)count) {
        return &ECBase::ECDynArray<T>::s_default;
    }
    return p + index;
}

// FUNCTION: 0x0054D320
bool GraphicsStructures::Object::RemoveAnimationTree(const void* name)
{
    unsigned int index = FindAnimationTreeIndex(name);
    if ((int)index < 0) {
        return false;
    }
    ECBase::ECDynArray<Animation::ModelAnimationTree*>* arr = (ECBase::ECDynArray<Animation::ModelAnimationTree*>*)&animationTrees;
    Animation::ModelAnimationTree* tree = arr->At(index);
    if (tree != 0) {
        delete tree;
    }
    animationTrees.RemoveAtSwap(index);
    return true;
}
