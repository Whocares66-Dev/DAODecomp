#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {  }
struct TlkString { int v; };
namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N>
class Attribute {
public:
    int data[13];
    ~Attribute();
};

class SmartObject {
public:
    ~SmartObject();
    int pad[22];
};
}

class Tutorial : public SmartData::SmartObject {
public:
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr8c;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrC0;
public:
    ~Tutorial();
};

// FUNCTION: 0x00693590
Tutorial::~Tutorial()
{
}
