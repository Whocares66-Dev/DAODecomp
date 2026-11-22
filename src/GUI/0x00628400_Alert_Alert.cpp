// Candidate for 0x00628400 Alert::~Alert. Check: python tools/daocheck.py <this file>

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

namespace SmartData {
class NoMemberLookup {};
class ObjectIDMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T, class Lookup, class Storage, class Notify>
class Attribute {
public:
    int unk0, unk1, unk2, unk3;
    ~Attribute();
};

class SmartObject {
public:
    int pad0[0x58 / 4];
    ~SmartObject();
};
}

class Alert : public SmartData::SmartObject {
public:
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a58;
    SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a68;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a78;
    int pad2[(0xA0 - 0x88) / 4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> aA0;
    int pad3[(0xC8 - 0xB0) / 4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> aC8;
    int pad4[(0xF0 - 0xD8) / 4];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> aF0;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a100;
    int pad6[(0x128 - 0x110) / 4];
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a128;
    int pad7[(0x150 - 0x138) / 4];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a150;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a160;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a170;
    ~Alert();
};

// FUNCTION: 0x00628400
Alert::~Alert()
{
}
