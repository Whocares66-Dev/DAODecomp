#include "GUI/GUIPaperdollEntries.h"

// FUNCTION: 0x007B7FE0
GUI::GUIPaperdoll::CharData::CharData(const CharData& other)
    : a58(other.a58), a68(other.a68), a78(other.a78), a88(other.a88), a98(other.a98), aC0(other.aC0), aDC(other.aDC),
      aF8(other.aF8), a114(other.a114), a130(other.a130)
{
    AddNamedMember(L"Gender", &a58);
    AddNamedMember(L"Race", &a68);
    AddNamedMember(L"Class", &a78);
    AddNamedMember(L"Background", &a88);
    AddNamedMember(L"Name", &a98);
    AddNamedMember(L"AttributeIDs", &aC0);
    AddNamedMember(L"AttributePoints", &aDC);
    AddNamedMember(L"Abilities", &aF8);
    AddNamedMember(L"Filename", &a130);
}
