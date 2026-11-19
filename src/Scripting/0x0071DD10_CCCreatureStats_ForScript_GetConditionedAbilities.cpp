namespace std {
template<class T> class vector {
public:
    void push_back(const T* v);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
    int unk0;
    T* begin;
    T* end;
    unsigned int size() { return begin == 0 ? 0 : (unsigned int)(((int)end - (int)begin) >> 2); }
};
}

class CCCreatureStats {
public:
    int pad0[0xf8 / 4];
    ECBase::ECDynArray<int> activeModalAbilities;
    int ForScript_CanUseConditionedAbility(int ability, int conditions, int flag);
    void ForScript_GetConditionedAbilities(std::vector<unsigned int>* out, int conditions);
};

// FUNCTION: 0x0071DD10
void CCCreatureStats::ForScript_GetConditionedAbilities(std::vector<unsigned int>* out, int conditions)
{
    for (unsigned int i = 0; i < activeModalAbilities.size(); ++i) {
        int* elem = (i < activeModalAbilities.size()) ? activeModalAbilities.begin + i : &ECBase::ECDynArray<int>::s_default;
        int r = ForScript_CanUseConditionedAbility(*elem, conditions, 0);
        if (r != 1) {
            int* p = (i < activeModalAbilities.size()) ? activeModalAbilities.begin + i : &ECBase::ECDynArray<int>::s_default;
            out->push_back((const unsigned int*)p);
        }
    }
}
