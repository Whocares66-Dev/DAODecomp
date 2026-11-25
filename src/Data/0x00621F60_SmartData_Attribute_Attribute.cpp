#include <vector>
#include "Messages/Observable.h"
#include "SmartData/IAttribute.h"
inline SmartData::IAttribute::~IAttribute() {}
// IAttribute uses no hash_map declarations; suppress its legacy dependency,

namespace GUI {
namespace GUICommunityFeatures {
class GUIAchievementInfo;
}
}

namespace Messages {

}
#include "SmartData/Attribute.h"

// FUNCTION: 0x00621F60
template<>
SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
