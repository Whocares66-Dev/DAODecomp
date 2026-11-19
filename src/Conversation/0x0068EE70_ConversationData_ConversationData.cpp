// Candidate for 0x0068EE70 ConversationData::~ConversationData.

class Response;

namespace ECBase {
class ECString;
template<class T> class ECDynArray;
}

namespace SmartData {
struct NoMemberLookup;
struct IndexedPointerMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template<class T, class L, class S, class N> class Attribute;

template<> class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    ~Attribute();
    int pad[4];
};

template<> class Attribute<ECBase::ECDynArray<Response*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    ~Attribute();
    int pad[7];
};

template<> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    ~Attribute();
    int pad[10];
};

class SmartObject {
public:
    ~SmartObject();
    int pad[0x58 / 4];
};
}

class ConversationData : public SmartData::SmartObject {
public:
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> npcLine;          // +0x58
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> picture;          // +0x80
    SmartData::Attribute<ECBase::ECDynArray<Response*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> responses;  // +0xA8
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> responsesReady;     // +0xC4
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> hasVO;              // +0xD4
    void* owner;                                 // +0xE4
    ~ConversationData();
};

// FUNCTION: 0x0068EE70
ConversationData::~ConversationData()
{
}
