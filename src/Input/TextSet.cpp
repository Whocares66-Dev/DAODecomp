#include "../../include/InputModeGroup/TextSet.h"

struct NodeHead {
    int pad[2];
    bool value;
};

struct KeyFlag {
    std::wstring key;
    unsigned char flag;
    KeyFlag(const std::wstring& k, unsigned char* f) : key(k) { flag = *f; }
};

// From src/Input/0x0088F5A0_InputModeGroup_TextSet_Insert.cpp
// FUNCTION: 0x0088F5A0
bool InputModeGroup::TextSet::Insert(const std::wstring& text, unsigned char* flag)
{
    int local38[3];
    KeyFlag kf(text, flag);
    NodeHead* node = (NodeHead*)FUN_0088F280(local38, &kf.key);
    bool r = node->value;
    return r;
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
