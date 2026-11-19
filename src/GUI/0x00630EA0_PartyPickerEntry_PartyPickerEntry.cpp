// Candidate for 0x00630EA0 PartyPickerEntry::~PartyPickerEntry.

struct CCCreature;
struct TlkString;
namespace ECBase { class ECString; }
namespace SmartData {
struct PointerMemberLookup;
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template<class T, class L, class S, class N, int Size>
class Attribute {
public:
    ~Attribute();
    int pad[Size / 4];
};

class SmartObject {
public:
    ~SmartObject();
    int pad0[0x58 / 4];
};
}

class PartyPickerEntry : public SmartData::SmartObject {
public:
    ~PartyPickerEntry();
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10> objectId;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x28> tag;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10> state;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x34> name;
    SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification, 0x10> creature;
};

// FUNCTION: 0x00630EA0
PartyPickerEntry::~PartyPickerEntry()
{
}
