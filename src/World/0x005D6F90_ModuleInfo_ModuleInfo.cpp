// Candidate for 0x005D6F90 ModuleInfo::~ModuleInfo.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {  }
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute {
public:
    int pad[10];
    ~Attribute();
};

class SmartObject {
public:
    ~SmartObject();
    int pad[0x16];
};
}

class ModuleInfo : public SmartData::SmartObject {
public:
    ~ModuleInfo();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr80;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrA8;
};

// FUNCTION: 0x005D6F90
ModuleInfo::~ModuleInfo()
{
}
