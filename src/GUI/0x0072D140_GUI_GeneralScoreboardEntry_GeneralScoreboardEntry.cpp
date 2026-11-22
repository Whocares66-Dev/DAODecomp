// Candidate for 0x0072D140 GUI::GeneralScoreboardEntry::~GeneralScoreboardEntry.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, class L, class S, class N, int SIZE>
class Attribute {
public:
    char pad[SIZE];
    ~Attribute();
};

class SmartObject {
public:
    ~SmartObject();
    char pad0[0x58];
};
}

namespace GUI {
class GeneralScoreboardEntry : public SmartData::SmartObject {
public:
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x28> attr58;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10> attr80;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10> attr90;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10> attrA0;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10> attrB0;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10> attrC0;
public:
    ~GeneralScoreboardEntry();
};
}

// FUNCTION: 0x0072D140
GUI::GeneralScoreboardEntry::~GeneralScoreboardEntry()
{
}
