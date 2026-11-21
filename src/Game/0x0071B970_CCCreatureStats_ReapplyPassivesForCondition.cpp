extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* capacityEnd;

    unsigned int size() const;
    __forceinline unsigned int inline_size() const {
        return first == 0 ? 0 : static_cast<unsigned int>(last - first);
    }
    __forceinline T& operator[](unsigned int i) {
        if (!(i < inline_size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned int i) {
        if (i < this->inline_size())
            return std::vector<T>::operator[](i);
        return s_default;
    }
};
}

class CCCreatureStats {
public:
    char pad0[0x150];
    ECBase::ECDynArray<unsigned int> talents[4];
    char pad190[0x1B8 - 0x190];
    int appliedStyleCondition;

    unsigned int GetWeaponStyleCondition();
    void ApplyPassive(unsigned int ability, int condition, bool apply);
    void ReapplyPassivesForCondition();
};

// FUNCTION: 0x0071B970
void CCCreatureStats::ReapplyPassivesForCondition() {
    int condition = GetWeaponStyleCondition();
    if (condition != appliedStyleCondition) {
        ECBase::ECDynArray<unsigned int>* list = talents;
        int remaining = 4;
        do {
            for (unsigned int i = 0; i < list->size(); ++i) {
                ApplyPassive((*list)[i], appliedStyleCondition, false);
                ApplyPassive((*list)[i], condition, true);
            }
            ++list;
        } while (--remaining);
        appliedStyleCondition = condition;
    }
}

