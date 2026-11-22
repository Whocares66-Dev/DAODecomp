#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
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
    virtual wchar_t* GetName();
};
}

namespace ECBase {

template<class T> class ECDynArray {
public:
    __declspec(noalias) void GetVectorRange(T** outBegin, T** outEnd);
};
}

namespace GraphicsStructures {
class Object {
public:
    virtual ~Object();
    virtual void vfunction1();
    virtual int GetAnimationTask();
    virtual void UpdateAnimationNow();
    virtual void* FindNodeByName(const wchar_t* name);
    virtual Animation::ModelAnimationTree* FindAnimationTree(ECBase::ECString* treeName);
private:
    int pad0[(0x17c - 4) / 4];
    ECBase::ECDynArray<Animation::ModelAnimationTree*> animationTrees;
};
}

// FUNCTION: 0x005485E0
Animation::ModelAnimationTree* GraphicsStructures::Object::FindAnimationTree(ECBase::ECString* treeName)
{
    Animation::ModelAnimationTree** begin;
    Animation::ModelAnimationTree** end;
    animationTrees.GetVectorRange(&begin, &end);
    Animation::ModelAnimationTree** it = begin;
    Animation::ModelAnimationTree** last = end;
    ECBase::ECString* key = treeName;
    if (it < last) {
        do {
            wchar_t* name = (*it)->GetName();
            if (key->EqualsNoCase(name) == 1) {
                return *it;
            }
            ++it;
        } while (it < last);
    }
    return 0;
}

