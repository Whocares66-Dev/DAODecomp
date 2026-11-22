#include <intrin.h>
extern "C" void __cdecl _invalid_parameter_noinfo();

#define STDWSTRING_GS_BUFFER
#include "StdWString.h"

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* begin;
    T* end;
    T* capacityEnd;

    void append(const vector& source);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& checked(unsigned index) const {
        if (index >= size())
            _invalid_parameter_noinfo();
        return this->begin[index];
    }
    void SwapRemoveAt(unsigned int index);

    __forceinline unsigned int size() const {
        return this->begin == 0 ? 0 : static_cast<unsigned int>(this->end - this->begin);
    }

    __forceinline const T& at(unsigned int index) const {
        if (index < size())
            return checked(index);
        return s_default;
    }

    __forceinline T& operator[](unsigned int index) {
        if (index < size())
            return checked(index);
        return s_default;
    }
};
}

typedef ECBase::ECDynArray<unsigned int> AbilityList;
int __cdecl GetAbilityType(unsigned int ability, int hint);

class CCCreatureStats {
public:
    const AbilityList* GetAbilityVector(int type);
    float ForScript_GetRemainingCooldown(unsigned int ability, std::wstring& tag);
    bool GetAbilityList(AbilityList* out, unsigned int type, int onlyCooling);
};

// FUNCTION: 0x0071D920
bool CCCreatureStats::GetAbilityList(AbilityList* out, unsigned int type, int onlyCooling) {
    if (type == 4)
        return false;
    if (type != 0) {
        if (type - 1 >= 4)
            return false;
        out->append(*GetAbilityVector(type));
    } else {
        for (unsigned int t = 1; t <= 3; ++t)
            out->append(*GetAbilityVector(t));
    }

    if (onlyCooling) {
        for (int i = out->size() - 1; i >= 0; --i) {
            GetAbilityType(out->at(i), 0);
            std::wstring tag;
            unsigned int cooldownAbility = (*out)[i];
            float cooldown = ForScript_GetRemainingCooldown(cooldownAbility, tag);
            if (cooldown <= 0.0f)
                out->SwapRemoveAt(i);
        }
    }
    return true;
}
