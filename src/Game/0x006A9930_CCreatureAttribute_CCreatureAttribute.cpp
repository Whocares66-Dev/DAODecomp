// Candidate for 0x006A9930 CCreatureAttribute::~CCreatureAttribute.

#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
class CCreatureAttribute : public SmartData::SmartObject {
public:
    virtual ~CCreatureAttribute();
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> base;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> current;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> total;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> modifier;
};

// FUNCTION: 0x006A9930
CCreatureAttribute::~CCreatureAttribute()
{
}
