#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// Candidate for 0x00624140 GUI::GUICommunityFeatures::GUIAchievementInfo::GUIAchievementInfo

// The reconstructed headers carry different declarations of their dependencies.
// Give each header's private declarations their own scope.
#include <string.h>
#include <wchar.h>
#include <windows.h>
#include <stdarg.h>
#include <xstring>
#include "ECBase/ECString.h"

#undef GetClassInfo
#undef RegisterClass

#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"

#include "Messages/MessageObserver.h"

#include "Messages/Observable.h"


namespace OnlineFeatures {
class Achievement {
public:
    Achievement();
    ~Achievement();
    char pad[0x124];
};
}






namespace GUI {
namespace GUICommunityFeatures {
class GUIAchievementInfo : public SmartData::SmartObject {
public:
    GUIAchievementInfo(OnlineFeatures::Achievement* record);
    virtual ~GUIAchievementInfo();
    void Init(OnlineFeatures::Achievement* a);
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m58;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m68;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m78;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mA0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mC8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mF0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m118;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m140;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m168;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m178;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m188;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m198;
};
}
}




#pragma inline_depth(0)
// FUNCTION: 0x00624510
GUI::GUICommunityFeatures::GUIAchievementInfo::GUIAchievementInfo(OnlineFeatures::Achievement* record)
    : m58(0), m68(0), m78(ECBase::ECString()), mA0(ECBase::ECString()),
      mC8(ECBase::ECString()), mF0(ECBase::ECString()), m118(ECBase::ECString()), m140(ECBase::ECString()),
      m168(false), m178(false), m188(false), m198(false)
{
    Init(record);
}



