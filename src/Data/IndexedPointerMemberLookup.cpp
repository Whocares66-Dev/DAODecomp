#include "GUI/GUIPaperdoll.h"
#include "GUI/AppearanceSlider.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/IndexedPointerMemberLookup.h"

class Backpack;
class CCWayPoint;
class ItemRepository;
class MapLocation;
class MapTravelPoint;
class PartyTacticEntry;
class PlotItems;

namespace GUI {
class AppearanceSliderGroup;
class Recipe;
class GeneralScoreboardEntry;
} // namespace GUI

// FUNCTION: 0x007268E0
template <>
int SmartData::IndexedPointerMemberLookup<
    ECBase::ECDynArray<GUI::Recipe *> >::GetMemberId(void *name) {
  return static_cast<ECBase::ECString *>(name)->WideToLongSigned();
}

// FUNCTION: 0x0072D290
template <>
void *SmartData::IndexedPointerMemberLookup<
    ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >::
    GetMemberName(ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> *,
                  unsigned int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x00738CA0
template <>
void *SmartData::IndexedPointerMemberLookup<
    ECBase::ECDynArray<GUI::AppearanceSliderGroup *> >::
    GetMemberName(ECBase::ECDynArray<GUI::AppearanceSliderGroup *> *,
                  unsigned int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x00738F20
template <>
void *SmartData::IndexedPointerMemberLookup<
    ECBase::ECDynArray<GUI::AppearanceSlider<float> *> >::
    GetMemberName(ECBase::ECDynArray<GUI::AppearanceSlider<float> *> *,
                  unsigned int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x0073F870
template <>
void *SmartData::IndexedPointerMemberLookup<Backpack>::GetMemberName(
    Backpack *, unsigned int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x0073F960
template <>
void *SmartData::IndexedPointerMemberLookup<PlotItems>::GetMemberName(
    PlotItems *, unsigned int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x0074D3F0
template <>
void *SmartData::IndexedPointerMemberLookup<ItemRepository>::GetMemberName(
    ItemRepository *, unsigned int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x007AE9D0
template <>
void *
SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyTacticEntry *> >::
    GetMemberName(ECBase::ECDynArray<PartyTacticEntry *> *,
                  unsigned int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x007B5200
template <>
void *SmartData::IndexedPointerMemberLookup<
    ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> >::
    GetMemberName(ECBase::ECDynArray<GUI::GUIPaperdoll::CharData *> *,
                  unsigned int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x007C3DE0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCWayPoint *> >::
    GetMemberName(ECBase::ECDynArray<CCWayPoint *> *, unsigned int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x007C69C0
template <>
void *
SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<MapTravelPoint *> >::
    GetMemberName(ECBase::ECDynArray<MapTravelPoint *> *, unsigned int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}

// FUNCTION: 0x007C6C30
template <>
void *
SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<MapLocation *> >::
    GetMemberName(ECBase::ECDynArray<MapLocation *> *, unsigned int index) {
  static ECBase::ECString s_name;
  s_name.IntToWide(index);
  return &s_name;
}
