namespace std {
class wstring {
public:
    int pad0;
    const wchar_t* ptr;
    int pad1[4];
    unsigned int capacity;
    __declspec(noinline) const wchar_t* c_str() { return capacity < 8 ? (const wchar_t*)&ptr : ptr; }
};
}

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
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual float GetClipLength(const wchar_t* name);
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    static T s_default;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return first[i];
    }
    T& At(unsigned int i) {
        if (i < size()) return (*this)[i];
        return s_default;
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
    virtual Animation::ModelAnimationTree* FindAnimationTree(const void* p);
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
    virtual void GetAnimationNodeClipName();
    virtual void RemoveAllAnimationTrees();
    virtual void UpdatePhase();
    virtual void* GetCurrentScene();
    virtual float GetClipLength(std::wstring* name, const void* param);
private:
    int pad0[(0x17c - 4) / 4];
    ECBase::ECDynArray<Animation::ModelAnimationTree*> animationTrees;
};
}

// FUNCTION: 0x00547210
float GraphicsStructures::Object::GetClipLength(std::wstring* name, const void* param)
{
    float result = -1.0f;
    if (((const int*)param)[5] != 0) {
        Animation::ModelAnimationTree* tree = FindAnimationTree(param);
        if (tree != 0) {
            const wchar_t* s;
            if (name->capacity >= 8) s = name->ptr;
            else s = (const wchar_t*)&name->ptr;
            result = tree->GetClipLength(s);
        }
        return result;
    }
    unsigned int i = 0;
    while (i < animationTrees.size()) {
        if (result != -1.0f) return result;
        Animation::ModelAnimationTree* t = animationTrees.At(i);
        result = t->GetClipLength(name->c_str());
        ++i;
    }
    return result;
}
