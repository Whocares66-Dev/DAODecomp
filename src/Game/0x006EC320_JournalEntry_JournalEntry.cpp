// Candidate for 0x006EC320 JournalEntry::~JournalEntry.

namespace ECBase {
struct ECString;
struct TlkString;
}

namespace SmartData {
class SmartObject {
public:
    ~SmartObject();
    int pad0[0x58 / 4];
};

template <class T, int Size>
class Attribute {
public:
    ~Attribute();
    int pad[Size / 4];
};
}

class JournalEntry : public SmartData::SmartObject {
public:
    ~JournalEntry();
    SmartData::Attribute<ECBase::ECString, 0x28> resRef;
    SmartData::Attribute<ECBase::TlkString, 0x34> name;
    SmartData::Attribute<ECBase::TlkString, 0x34> description;
    SmartData::Attribute<ECBase::ECString, 0x28> parentPlot;
    SmartData::Attribute<ECBase::ECString, 0x28> areaTag;
    SmartData::Attribute<bool, 0x10> completed;
    SmartData::Attribute<ECBase::ECString, 0x28> plotGroup;
    SmartData::Attribute<bool, 0x10> updated;
    SmartData::Attribute<ECBase::ECString, 0x28> offerId;
};

// FUNCTION: 0x006EC320
JournalEntry::~JournalEntry()
{
}
