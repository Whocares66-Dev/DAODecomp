extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int unk00;
    struct {
        T* first;
        T* last;
        T* end;

        __forceinline unsigned int count() const {
            return first == 0 ? 0 : static_cast<unsigned int>(last - first);
        }
    } bounds;

    unsigned int size() const;

    __forceinline unsigned int countFrom(T* const& first) const {
        return first == 0 ? 0 : static_cast<unsigned int>(bounds.last - first);
    }

    __forceinline const T& checkedAt(T* const& first, unsigned int index) const {
        if (index >= countFrom(first))
            _invalid_parameter_noinfo();
        return first[index];
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;

    __forceinline const T& operator[](unsigned int index) const {
        T* const& first = this->bounds.first;
        if (index < this->countFrom(first))
            return this->checkedAt(first, index);
        return s_default;
    }
};
}

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class GuiAbilityRecord {
public:
    char pad0[0x1b8];
    SmartData::Attribute guiType;
};

class GuiAbilityRecords {
public:
    static GuiAbilityRecord* Find(unsigned int id);
};

typedef ECBase::ECDynArray<unsigned int> AbilityList;

class CCCreatureStats {
public:
    char pad0[0x150];
    AbilityList talents[4];
    const AbilityList* GetAbilityVector(int abilityType);
    int CountAbilities(unsigned int type, int guiType);
};

// FUNCTION: 0x0071A2F0
int CCCreatureStats::CountAbilities(unsigned int type, int guiType) {
    int count = 0;
    if (type == 0) {
        for (unsigned int k = 0; k < 4; ++k) {
            const AbilityList& list = talents[k];
            if (guiType == 0) {
                count += list.bounds.count();
            } else {
                for (unsigned int i = 0; i < list.size(); ++i) {
                    GuiAbilityRecord* record = GuiAbilityRecords::Find(list[i]);
                    if (record && record->guiType.Get() == guiType)
                        ++count;
                }
            }
        }
        return count;
    }

    if (guiType == 0) {
        const AbilityList* list = GetAbilityVector(type);
        const unsigned int* first = list->bounds.first;
        return first == 0 ? 0 : static_cast<unsigned int>(list->bounds.last - first);
    }

    const AbilityList& list = *GetAbilityVector(type);
    for (unsigned int i = 0; i < list.size(); ++i) {
        GuiAbilityRecord* record = GuiAbilityRecords::Find(list[i]);
        if (record && record->guiType.Get() == guiType)
            ++count;
    }
    return count;
}
