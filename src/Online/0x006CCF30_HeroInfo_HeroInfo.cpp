#include "HeroInfo.h"
#include <utility>

// FUNCTION: 0x006CCF30
HeroInfo::HeroInfo(std::pair<ECBase::ECString, std::pair<unsigned, int> > info)
    : unk58(info.second.first), unk5C(info.second.second), m60(0), m70(ECBase::ECString()), m98(info.first), mB4(LocString()), mE8(0),
      mF8(LocString()), m12C(LocString()), m160(LocString()),
      m194(ECBase::ECString()), m1BC(ECBase::ECString()), m1E4(ECBase::ECString()), m20C(ECBase::ECString())
{
    AddNamedMember(L"Level", &m60);
    AddNamedMember(L"Name", &m70);
    AddNamedMember(L"Class", &mB4);
    AddNamedMember(L"ClassID", &mE8);
    AddNamedMember(L"Race", &mF8);
    AddNamedMember(L"Gender", &m12C);
    AddNamedMember(L"Background", &m160);
    AddNamedMember(L"LastPlayed", &m194);
    AddNamedMember(L"TimePlayed", &m1BC);
    AddNamedMember(L"LastLocation", &m20C);
    AddNamedMember(L"Screenshot", &m1E4);
}
