namespace GUI { class ChampionshipScoreboardEntry; }
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

// FUNCTION: 0x0072C600
template<>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>>::GetMemberName(ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
