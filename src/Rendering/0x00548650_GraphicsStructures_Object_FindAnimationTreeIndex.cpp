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
    int FindAnimationTreeIndex(ECBase::ECString* treeName);
private:
    int pad0[(0x17c - 4) / 4];
    ECBase::ECDynArray<Animation::ModelAnimationTree*> animationTrees;
};
}

// FUNCTION: 0x00548650
int GraphicsStructures::Object::FindAnimationTreeIndex(ECBase::ECString* treeName)
{
    Animation::ModelAnimationTree** end;
    Animation::ModelAnimationTree** begin;
    animationTrees.GetVectorRange(&begin, &end);
    Animation::ModelAnimationTree** it = begin;
    int index = 0;
    if (it < end) {
        do {
            wchar_t* name = (*it)->GetName();
            char r = treeName->EqualsNoCase(name);
            if (r == 1) {
                return index;
            }
            ++it;
            ++index;
        } while (it < end);
    }
    return -1;
}
