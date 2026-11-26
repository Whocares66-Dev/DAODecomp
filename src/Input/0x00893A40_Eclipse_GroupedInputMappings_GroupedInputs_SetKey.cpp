#include "Eclipse/GroupedInputMappings.h"
#include "InputWord.h"
#include "InputMapper.h"
#include "Input.h"

namespace std {
template<> inline __declspec(noinline) size_t vector<Eclipse::GroupedInputMappings::Mapping>::size() const
{
    return _Myfirst == 0 ? 0 : _Mylast - _Myfirst;
}
}

// FUNCTION: 0x00893A40
void Eclipse::GroupedInputMappings::GroupedInputs::SetKey(const InputWord& word, int slot)
{
    keysToSave |= 1u << slot;
    ECBase::ECDynArray<Mapping>* mappings = &firstKeyMappings;
    StringAttr* attr = &fieldA0;
    unsigned int* keyWord = &keyWord0;

    if (slot == 1) {
        mappings = &secondKeyMappings;
        attr = &fieldC8;
        keyWord = &keyWord1;
    }

    for (unsigned int i = 0; i < mappings->size(); ++i) {
        if ((*mappings)[i].isMapper) {
            InputMapper::Get()->SetMappingValue((*mappings)[i].mappingIndex, &word);
        } else {
            Input::Get()->Bind(&(*mappings)[i].inputIndex, reinterpret_cast<int>(&word));
        }
    }

    *keyWord = word.value;
    attr->Set(word.ToDisplayText());
}
