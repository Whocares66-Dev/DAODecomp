// Candidate for 0x006ECF20 ChanterEntry::~ChanterEntry.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N, int SZ>
class Attribute {
public:
    char data[SZ];
    ~Attribute();
};

class SmartObject {
public:
    ~SmartObject();
    char pad0[0x58];
};
}

namespace ECBase {  }
struct TlkString {};

class ChanterEntry : public SmartData::SmartObject {
public:
    ~ChanterEntry();
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x34> name;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x34> journalText;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10> accepted;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x28> plotRef;
    int acceptFlag;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x28> field_FC;
};

// FUNCTION: 0x006ECF20
ChanterEntry::~ChanterEntry()
{
}
