#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Animation {
class ModelAnimationTree;
}

namespace ECBase {


template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    int unk12;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
    T& operator[](unsigned n) { if (!(n < size())) _invalid_parameter_noinfo(); return first[n]; }
    T& At(unsigned n) { if (n < size()) return (*this)[n]; return s_default; }
};
}

namespace GraphicsStructures {
class Object {
public:
    bool PlayAnimationNodes(ECBase::ECString* treeName, ECBase::ECDynArray<ECBase::ECString>* nodeNames, float speed, float startTime);
    int FindAnimationTreeIndex(ECBase::ECString* treeName);
    bool PlayNodeOnTree(Animation::ModelAnimationTree* tree, const ECBase::ECString* nodeName, float speed, float startTime);
private:
    int pad0[0x17c / 4];
    ECBase::ECDynArray<Animation::ModelAnimationTree*> animationTrees;
};
}

// FUNCTION: 0x00548730
bool GraphicsStructures::Object::PlayAnimationNodes(ECBase::ECString* treeName, ECBase::ECDynArray<ECBase::ECString>* nodeNames, float speed, float startTime)
{
    int index = FindAnimationTreeIndex(treeName);
    bool result = false;
    if (index != -1) {
        Animation::ModelAnimationTree* tree = animationTrees.At(index);
        ECBase::ECDynArray<ECBase::ECString>* names = nodeNames;
        result = names->size() != 0 && tree != 0;
        if (tree != 0) {
            unsigned n = names->size();
            for (unsigned i = 0; i < n; ++i) {
                ECBase::ECString* nodeName = &names->At(i);
                bool r = PlayNodeOnTree(tree, nodeName, speed, startTime);
                result = result & r;
            }
        }
    }
    return result;
}
