#include "../../include/InputModeGroup/TextSet.h"

struct NodeHead {
    int pad[2];
    bool value;
};

struct KeyFlag {
    ECBase::ECString key;
    unsigned char flag;
    KeyFlag(const ECBase::ECString& k, unsigned char* f) : key(k) { flag = *f; }
};

// The map's value (key and flag) is the caller's temporary (no /GS buffer cookie, as the original): an inline helper
// taking it by const reference.
__forceinline NodeHead* InsertKeyFlag(InputModeGroup::TextSet* set, int* out, const KeyFlag& value)
{
    return (NodeHead*)set->FUN_0088F280(out, (ECBase::ECString*)&value.key);
}

// From src/Input/0x0088F5A0_InputModeGroup_TextSet_Insert.cpp
// FUNCTION: 0x0088F5A0
bool InputModeGroup::TextSet::Insert(const ECBase::ECString& text, unsigned char* flag)
{
    int local38[3];
    return InsertKeyFlag(this, local38, KeyFlag(text, flag))->value;
}

// From src/Input/0x0088F930_InputModeGroup_TextSet_TextSet_constInputModeGroup_TextSet.cpp
// FUNCTION: 0x0088F930
InputModeGroup::TextSet::TextSet(const TextSet& other)
    : map0(other.map0), text(other.text)
{
    flag = other.flag;
}

// From src/Input/0x0088F9A0_InputModeGroup_TextSet_TextSet.cpp
// FUNCTION: 0x0088F9A0
InputModeGroup::TextSet::TextSet(bool flag)
{
    this->flag = flag;
}
