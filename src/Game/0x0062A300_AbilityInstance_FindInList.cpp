#include <windows.h>

class AbilityInstance;
class Ability;

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int size();
    unsigned int InlineSize() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int n) {
        if (!(n < InlineSize())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    __forceinline T* At(unsigned int index);
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
class ECString {
public:
    char pad0[0x14];
    unsigned int unk14;
    bool EqualsNoCase(ECString* other);
};
}

namespace SmartData {
template<class T> class Attribute {
public:
    T Get();
};
}

class Stub {
public:
    ECBase::ECString* GetAddress_0xC();
};

class Ability {
public:
    char pad0[0x58];
    SmartData::Attribute<int> abilityId;
};

class AbilityInstance {
public:
    char pad0[0x58];
    SmartData::Attribute<Ability*> abilityTemplate;
    char pad1[0xc8 - 0x58 - sizeof(SmartData::Attribute<Ability*>)];
    SmartData::Attribute<ECBase::ECString> sourceItemTag;
    static AbilityInstance* __stdcall FindInList(int abilityId, std::vector<AbilityInstance*>* instanceList, ECBase::ECString* itemTag);
};

namespace std {
template<class T> __forceinline T* vector<T>::At(unsigned int index) {
    if (index < InlineSize()) return &(*this)[index];
    return &ECBase::ECDynArray<T>::s_default;
}
}

// FUNCTION: 0x0062A300
AbilityInstance* __stdcall AbilityInstance::FindInList(int abilityId, std::vector<AbilityInstance*>* instanceList, ECBase::ECString* itemTag)
{
    std::vector<AbilityInstance*>* list = instanceList;
    unsigned int i = 0;
    AbilityInstance* inst;
    if (list->size() > 0) {
        do {
            AbilityInstance** slot = list->At(i);
            inst = *slot;
            if (inst != 0 && inst->abilityTemplate.Get() != 0 &&
                inst->abilityTemplate.Get()->abilityId.Get() == abilityId &&
                (itemTag == 0 || itemTag->unk14 == 0 ||
                 itemTag->EqualsNoCase(((Stub*)((char*)inst + 0xc8))->GetAddress_0xC()))) {
                return inst;
            }
            i = i + 1;
        } while (i < list->size());
    }
    return 0;
}
