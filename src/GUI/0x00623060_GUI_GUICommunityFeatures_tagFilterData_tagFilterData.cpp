#include "GUI/GUICommunityFeatures.h"

// FUNCTION: 0x00623060
GUI::GUICommunityFeatures::tagFilterData::tagFilterData(ECBase::ECString name, ShotFilter value)
    : sFilterName(ECBase::ECString())
{
    AddNamedMember(L"sFilterName", &sFilterName);
    *sFilterName.GetValueAddress() = name;
    filter = value;
}
