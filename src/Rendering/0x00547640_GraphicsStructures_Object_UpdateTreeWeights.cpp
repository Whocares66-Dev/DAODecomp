extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    void* allocator;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned int Count() const { if (!first) return 0; return (unsigned int)(last-first); }
    __forceinline T& operator[](unsigned int i) {
        if (!(i < Count())) _invalid_parameter_noinfo();
        return first[i];
    }
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < this->Count()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}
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
    virtual void Advance(double dt, bool apply);
    virtual void UpdateWeights();
};
}
namespace GraphicsStructures {
class Object {
public:
    void UpdateTreeWeights();
    int pad0[0x17c / 4];
    ECBase::ECDynArray<Animation::ModelAnimationTree*> animationTrees;
};
}
// FUNCTION: 0x00547640
void GraphicsStructures::Object::UpdateTreeWeights()
{
    unsigned int i = 0; while (i < animationTrees.Count()) { animationTrees[i]->UpdateWeights(); ++i; }
}
