// Candidate for 0x006F2B80 CodexEntry::~CodexEntry.

struct TlkString;
namespace ECBase {
struct ECString;
template<class T> struct ECDynArray;
}

namespace SmartData {
struct NoMemberLookup;
struct IndexedMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template<class T, class L, class S, class O>
class Attribute {
public:
    ~Attribute();
};

class SmartObject {
public:
    ~SmartObject();
    int pad[0x58 / 4];
};
}

class CodexEntry : public SmartData::SmartObject {
public:
    ~CodexEntry();
private:
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> resRef;
    char pad0[0x27];
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> name;
    char pad1[0x33];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> index;
    char pad2[0x0f];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> locked;
    char pad3[0x0f];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> updated;
    char pad4[0x0f];
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> descriptions;
};

// FUNCTION: 0x006F2B80
CodexEntry::~CodexEntry() {}
