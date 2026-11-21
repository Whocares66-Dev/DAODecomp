extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
    int unk0[7];
};
}

namespace ECBase {
class ECString : public std::wstring {};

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
    ECBase::ECDynArray<std::wstring> temporaryAnimationTrees;

    void ApplyAnimationTree(int kind, std::wstring* name, bool flag);
    void RemoveTemporaryAnimationTrees();
};

typedef ECBase::ECDynArray<std::wstring> TreeNames;

static __forceinline std::wstring* TreeNameOrDefault(TreeNames* trees, unsigned index, unsigned byteOffset)
{
    std::wstring* volatile& first = trees->first;
    std::wstring* begin = first;
    if (begin == 0 || index >= static_cast<unsigned>(trees->last - begin))
        return &ECBase::ECDynArray<ECBase::ECString>::s_default;

    return reinterpret_cast<std::wstring*>(reinterpret_cast<char*>(first) + byteOffset);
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
        byteOffset += sizeof(std::wstring);
    }
    trees->Clear(false);
}

// FUNCTION: 0x006B5D00
void CCCreature::RemoveTemporaryAnimationTrees()
{
    RemoveTrees(0, this, &temporaryAnimationTrees);
}

