#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
// Candidate for 0x00707B80 GUI::GUIAchievementUnlocked::~GUIAchievementUnlocked.

#include "Resources.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}





namespace GUI {
class GUIScene {
public:
    ~GUIScene();
    int pad0[48];
};

class GUIAchievementUnlocked : public GUIScene {
public:
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0C0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr0E8;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr110;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr138;
    Resources iconRes;
    ~GUIAchievementUnlocked();
};
}

// FUNCTION: 0x00707B80
GUI::GUIAchievementUnlocked::~GUIAchievementUnlocked()
{
}
