#pragma inline_depth(0)
#define __forceinline __declspec(noinline) inline
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef __forceinline
#pragma optimize("", on)
class JointName {
    int storage[sizeof(std::wstring) / sizeof(int)];
public:
    __forceinline JointName(const wchar_t* text) {
        ((std::wstring*)this)->std::basic_string<wchar_t>::basic_string(text);
    }
    __forceinline ~JointName() { ((std::wstring*)this)->std::basic_string<wchar_t>::~basic_string(); }
    __forceinline operator const std::wstring&() const { return *(const std::wstring*)this; }
};
namespace Physics {
class JointPrototype {
public:
    int pad0[0xA0 / 4];
    void CopyCommonFieldsTo(JointPrototype* dest);
};

class RevoluteJointPrototype : public JointPrototype {
public:
    RevoluteJointPrototype(const std::wstring& name);
    RevoluteJointPrototype* Clone();
    int field_0xA0;
    int field_0xA4;
    int field_0xA8;
    int field_0xAC;
    int field_0xB0;
    int field_0xB4;
    int field_0xB8;
    int field_0xBC;
    int field_0xC0;
    int field_0xC4;
    int field_0xC8;
    int field_0xCC;
    float field_0xD0;
    float field_0xD4;
    unsigned int field_0xD8;
    unsigned int field_0xDC;
};
}

// FUNCTION: 0x00833370
Physics::RevoluteJointPrototype* Physics::RevoluteJointPrototype::Clone()
{
    RevoluteJointPrototype* dest = new RevoluteJointPrototype(JointName(L""));
    this->CopyCommonFieldsTo(dest);
    dest->field_0xA0 = field_0xA0;
    dest->field_0xA4 = field_0xA4;
    dest->field_0xA8 = field_0xA8;
    dest->field_0xAC = field_0xAC;
    dest->field_0xB0 = field_0xB0;
    dest->field_0xB4 = field_0xB4;
    dest->field_0xB8 = field_0xB8;
    dest->field_0xBC = field_0xBC;
    dest->field_0xC0 = field_0xC0;
    dest->field_0xC4 = field_0xC4;
    dest->field_0xC8 = field_0xC8;
    dest->field_0xCC = field_0xCC;
    dest->field_0xD0 = field_0xD0;
    dest->field_0xD4 = field_0xD4;
    dest->field_0xD8 = field_0xD8;
    dest->field_0xDC = field_0xDC;
    return dest;
}
