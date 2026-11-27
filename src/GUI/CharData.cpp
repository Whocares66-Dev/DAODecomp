#include "GUI/GUIPaperdollEntries.h"

// CharData declares no destructor: the compiler-generated one (no vftable stores, as in the exe) is emitted here.
// FUNCTION: 0x007B6FD0 GUI::GUIPaperdoll::CharData::~CharData
void EmitGUIPaperdollCharDataDestructor(GUI::GUIPaperdoll::CharData* object)
{
    object->GUI::GUIPaperdoll::CharData::~CharData();
}

// From src/GUI/0x007B7A60_GUI_GUIPaperdoll_CharData_CharData.cpp
// FUNCTION: 0x007B7A60
GUI::GUIPaperdoll::CharData::CharData()
    : a58(0)
    , a68(0)
    , a78(0)
    , a88(0)
    , a98(ECBase::ECString())
    , aC0(ECBase::ECDynArray<SmartData::Attribute<unsigned int> >(0))
    , aDC(ECBase::ECDynArray<SmartData::Attribute<int> >(0))
    , aF8(ECBase::ECDynArray<SmartData::Attribute<int> >(0))
    , a114(ECBase::ECDynArray<SmartData::Attribute<float> >(0))
    , a130(ECBase::ECString())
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

// From src/GUI/0x007B7FE0_GUI_GUIPaperdoll_CharData_CharData_constCharData.cpp
// FUNCTION: 0x007B7FE0
GUI::GUIPaperdoll::CharData::CharData(const CharData& other)
    : a58(other.a58)
    , a68(other.a68)
    , a78(other.a78)
    , a88(other.a88)
    , a98(other.a98)
    , aC0(other.aC0)
    , aDC(other.aDC)
    , aF8(other.aF8)
    , a114(other.a114)
    , a130(other.a130)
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
