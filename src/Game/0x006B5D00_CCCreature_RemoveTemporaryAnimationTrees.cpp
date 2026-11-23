#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {

}

namespace ECBase {


template<class T>
class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* end;

    __forceinline unsigned size() const {
        return first == 0 ? 0 : static_cast<unsigned>(last - first);
    }

    void Clear(bool release);
    static T s_default;
};
}

class CCCreature {
public:
    int pad0[0xCA0 / 4];
    ECBase::ECDynArray<ECBase::ECString> temporaryAnimationTrees;

    void ApplyAnimationTree(int kind, ECBase::ECString* name, bool flag);
    void RemoveTemporaryAnimationTrees();
};

typedef ECBase::ECDynArray<ECBase::ECString> TreeNames;

static __forceinline ECBase::ECString* TreeNameOrDefault(TreeNames* trees, unsigned index, unsigned byteOffset)
{
    ECBase::ECString* volatile& first = trees->first;
    ECBase::ECString* begin = first;
    if (begin == 0 || index >= static_cast<unsigned>(trees->last - begin))
        return &ECBase::ECDynArray<ECBase::ECString>::s_default;

    return reinterpret_cast<ECBase::ECString*>(reinterpret_cast<char*>(first) + byteOffset);
}

static __forceinline void RemoveTrees(unsigned index, CCCreature* creature, TreeNames* trees)
{
    unsigned byteOffset = 0;
    while (index < trees->size()) {
        // The checked index access repeats the loop's bounds test.
        if (!(index < trees->size()))
            _invalid_parameter_noinfo();
        creature->ApplyAnimationTree(2, TreeNameOrDefault(trees, index, byteOffset), false);
        ++index;
        byteOffset += sizeof(ECBase::ECString);
    }
    trees->Clear(false);
}

// FUNCTION: 0x006B5D00
void CCCreature::RemoveTemporaryAnimationTrees()
{
    RemoveTrees(0, this, &temporaryAnimationTrees);
}

