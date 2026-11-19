namespace SmartData {
struct TlkString { int pad[13]; };
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    int pad[4];
};

class SmartObject {
public:
    ~SmartObject();
    int pad0[0x58 / 4];
};
}

class PartyMemberApproval : public SmartData::SmartObject {
public:
    ~PartyMemberApproval();
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> objectId;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> approval;
    SmartData::Attribute<SmartData::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> desc;
};

// FUNCTION: 0x00630790
PartyMemberApproval::~PartyMemberApproval() {
}
