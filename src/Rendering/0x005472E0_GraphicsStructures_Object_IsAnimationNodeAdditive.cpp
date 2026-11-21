
namespace std {
class wstring {
public:
    unsigned short* c_str();
    int pad0;
    unsigned short* ptr;
    int pad8[3];
    unsigned size;
    unsigned res;
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) {
        if (!(i < size())) {
            _invalid_parameter_noinfo();
        }
        return first[i];
    }
    T& At(unsigned int i) {
        if (i < size()) {
            return (*this)[i];
        }
        return s_default;
    }
    static T s_default;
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
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual bool IsAdditive(const void* name, bool* additive);
    virtual void vf4C();
    virtual bool IsLooping(const void* name, bool* looping);
};
}

namespace GraphicsStructures {
class ObjectNode;

class Object {
public:
    virtual ~Object();
    virtual void vfunction1();
    virtual void GetAnimationTask();
    virtual void UpdateAnimationNow();
    virtual void FindNodeByName();
    virtual Animation::ModelAnimationTree* FindAnimationTree(const void* name);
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
    virtual void GetClipLength();
    virtual bool IsAnimationNodeAdditive(const void* clipName, const void* treeName);
    virtual void IsAnimationNodeOverride();
    virtual bool IsAnimationNodeLooping(const void* clipName, const void* treeName);
private:
    int pad0[0x178 / 4];
    ECBase::ECDynArray<Animation::ModelAnimationTree*> animationTrees;
};
}

// FUNCTION: 0x005472E0
bool GraphicsStructures::Object::IsAnimationNodeAdditive(const void* clipName, const void* treeName)
{
    bool looping = false;
    bool found = false;
    if (((const std::wstring*)treeName)->size != 0) {
        Animation::ModelAnimationTree* tree = FindAnimationTree(treeName);
        if (tree != 0) {
            const std::wstring* cn = (const std::wstring*)clipName;
            tree->IsAdditive(cn->res >= 8 ? (const void*)cn->ptr : (const void*)&cn->ptr, &looping);
        }
    } else {
        unsigned int i = 0;
        while (i < animationTrees.size() && !found) {
            Animation::ModelAnimationTree* tree = animationTrees.At(i);
            bool* out = &looping;
            found = tree->IsAdditive(((std::wstring*)clipName)->c_str(), out);
            ++i;
        }
    }
    return looping;
}

