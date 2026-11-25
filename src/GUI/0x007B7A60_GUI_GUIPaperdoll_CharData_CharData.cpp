#include "GUI/GUIPaperdollEntries.h"

// FUNCTION: 0x007B7A60
GUI::GUIPaperdoll::CharData::CharData()
    : a58(0), a68(0), a78(0), a88(0), a98(ECBase::ECString()),
      aC0(ECBase::ECDynArray<SmartData::Attribute<unsigned int> >(0)),
      aDC(ECBase::ECDynArray<SmartData::Attribute<int> >(0)),
      aF8(ECBase::ECDynArray<SmartData::Attribute<int> >(0)),
      a114(ECBase::ECDynArray<SmartData::Attribute<float> >(0)),
      a130(ECBase::ECString())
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
