#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
// Candidate for 0x006FC580 ArmyInfo::~ArmyInfo.

#include "Messages/MessageObserver.h"
#include "Messages/MessageReceiver.h"
#include <string>

template<> std::basic_string<wchar_t>::~basic_string();





class ArmyInfo : public SmartData::SmartObject {
public:
    int pad0[(0x5c - sizeof(SmartData::SmartObject)) / 4];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> armyId;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> state;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> health;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> updated;
    float cooldownTotal;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cooldownTime;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cooldownPercent;
    int eventType;
    unsigned int eventSource;
    unsigned int eventTarget;
    std::wstring eventString;

    virtual ~ArmyInfo();
};

// FUNCTION: 0x006FC580
ArmyInfo::~ArmyInfo()
{
}
