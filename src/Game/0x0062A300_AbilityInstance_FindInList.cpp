#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>

class AbilityInstance;
class Ability;

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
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
template<> vector<AbilityInstance*>::size_type vector<AbilityInstance*>::size() const;
}

template<class T> class VectorAccess : public std::vector<T> {
public:
    __forceinline unsigned int InlineSize() const {
        return this->_Myfirst == 0 ? 0 : (unsigned int)(this->_Mylast - this->_Myfirst);
    }
    __forceinline T* At(unsigned int index) {
        if (index < InlineSize()) {
            if (!(index < InlineSize())) _invalid_parameter_noinfo();
            return this->_Myfirst + index;
        }
        return &ECBase::ECDynArray<T>::s_default;
    }
};
template<class T> __forceinline T* ArrayAt(std::vector<T>* list, unsigned int index) {
    return static_cast<VectorAccess<T>*>(list)->At(index);
}

// FUNCTION: 0x0062A300
AbilityInstance* __stdcall AbilityInstance::FindInList(int abilityId, std::vector<AbilityInstance*>* instanceList, ECBase::ECString* itemTag)
{
    std::vector<AbilityInstance*>* list = instanceList;
    unsigned int i = 0;
    AbilityInstance* inst;
    if (list->size() > 0) {
        do {
            AbilityInstance** slot = ArrayAt(list, i);
            inst = *slot;
            if (inst != 0 && inst->abilityTemplate.Get() != 0 &&
                inst->abilityTemplate.Get()->abilityId.Get() == abilityId &&
                (itemTag == 0 || itemTag->size() == 0 ||
                 itemTag->EqualsNoCase(((Stub*)((char*)inst + 0xc8))->GetAddress_0xC()))) {
                return inst;
            }
            i = i + 1;
        } while (i < list->size());
    }
    return 0;
}
