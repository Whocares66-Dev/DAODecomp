namespace GUI {
namespace GUICommunityFeatures {
class GUIAchievementInfo {};
}
}
#include "SmartData/Attribute.h"

// FUNCTION: 0x00621F20
template <>
SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(GUI::GUICommunityFeatures::GUIAchievementInfo* const& value) : InternalStorage<GUI::GUICommunityFeatures::GUIAchievementInfo*>(value) {}
