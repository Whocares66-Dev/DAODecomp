#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include <windows.h>

// From src/Data/0x0072D290_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
namespace GUI
{
class GeneralScoreboardEntry;
}

// FUNCTION: 0x0072D290
template <>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*> >::GetMemberName(
    ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From src/Data/0x00738CA0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
namespace GUI
{
class AppearanceSliderGroup;
}

// FUNCTION: 0x00738CA0
template <>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::AppearanceSliderGroup*> >::GetMemberName(
    ECBase::ECDynArray<GUI::AppearanceSliderGroup*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From src/Data/0x0073F870_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class Backpack;

// FUNCTION: 0x0073F870
template <> void* SmartData::IndexedPointerMemberLookup<Backpack>::GetMemberName(Backpack* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From src/Data/0x0073F960_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class PlotItems;

// FUNCTION: 0x0073F960
template <> void* SmartData::IndexedPointerMemberLookup<PlotItems>::GetMemberName(PlotItems* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From src/Data/0x0074D3F0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class ItemRepository;

// FUNCTION: 0x0074D3F0
template <>
void* SmartData::IndexedPointerMemberLookup<ItemRepository>::GetMemberName(ItemRepository* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From src/Data/0x0076A180_SmartData_IndexedMemberLookup_GetMemberName.cpp
namespace SmartData
{
class IndexedMemberLookup
{
public:
    static void* __stdcall GetMemberName(void* array, unsigned int index);
};
}

// FUNCTION: 0x0076A180
void* __stdcall SmartData::IndexedMemberLookup::GetMemberName(void* array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString*)&s_name)->IntToWide(index);
    return &s_name;
}

// From src/Data/0x007AE9D0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class PartyTacticEntry;

// FUNCTION: 0x007AE9D0
template <>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyTacticEntry*> >::GetMemberName(
    ECBase::ECDynArray<PartyTacticEntry*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From src/Data/0x007C3DE0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class CCWayPoint;

// FUNCTION: 0x007C3DE0
template <>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCWayPoint*> >::GetMemberName(
    ECBase::ECDynArray<CCWayPoint*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From src/Data/0x007C69C0_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class MapTravelPoint;

// FUNCTION: 0x007C69C0
template <>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<MapTravelPoint*> >::GetMemberName(
    ECBase::ECDynArray<MapTravelPoint*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// From src/Data/0x007C6C30_SmartData_IndexedPointerMemberLookup_GetMemberName.cpp
class MapLocation;

// FUNCTION: 0x007C6C30
template <>
void* SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<MapLocation*> >::GetMemberName(
    ECBase::ECDynArray<MapLocation*>* array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
