// Candidate for 0x006F7070 Journal::~Journal.

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
template<class T> struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class PlotDestinationMap {
public:
    ~PlotDestinationMap();
    int pad[0x38 / 4];
};

class JournalEntry;
class PlotGroup;
class CodexGroup;
class CCObject;
class PlotTip;
class ConversationRecord;
class ChanterBoard;

namespace ECBase {
template<class T> class ECDynArray {
public:
    void DestroyAll(char freeStorage);
    void Clear(char freeStorage);
};
}

namespace SmartData {
struct IndexedPointerMemberLookup {};
struct PointerMemberLookup {};
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, int Size> class Attribute {
public:
    void* GetAddress_0xC();
    ~Attribute();
    int pad[Size / 4];
};
template<> class Attribute<JournalEntry*, PointerMemberLookup, 0x10> {
public:
    ~Attribute();
    int pad[4];
};
template<> class Attribute<ChanterBoard*, PointerMemberLookup, 0x10> {
public:
    ~Attribute();
    int pad[4];
};
template<> class Attribute<bool, NoMemberLookup, 0x10> {
public:
    ~Attribute();
    int pad[4];
};

class TokenIndex {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual unsigned int Hash(std::wstring* s);
};
class TokenManager {
public:
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
    int unk0;
    TokenIndex index;
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class AttributeBase {
public:
    virtual ~AttributeBase();
};
class AttributeCore {
public:
    virtual ~AttributeCore();
    int pad[(0x38 - 4) / 4];
};
class SmartObject : public Messages::MessageObserver, public AttributeBase, public AttributeCore {
public:
    virtual ~SmartObject();
};
}

struct LocString {
    unsigned char resolved;
    unsigned stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

class Journal : public SmartData::SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~Journal();
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry*>, SmartData::IndexedPointerMemberLookup, 0x1c> plotList;
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry*>, SmartData::IndexedPointerMemberLookup, 0x1c> completedPlots;
    std::vector<void*> orphans;
    SmartData::Attribute<ECBase::ECDynArray<PlotGroup*>, SmartData::IndexedPointerMemberLookup, 0x1c> plotGroups;
    SmartData::Attribute<ECBase::ECDynArray<CodexGroup*>, SmartData::IndexedPointerMemberLookup, 0x1c> codexGroups;
    SmartData::Attribute<JournalEntry*, SmartData::PointerMemberLookup, 0x10> activePlot;
    SmartData::Attribute<ChanterBoard*, SmartData::PointerMemberLookup, 0x10> chanterBoard;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, 0x10> codexUpdated;
    std::vector<void*> plotGiverIds;
    PlotDestinationMap plotDestinationMap;
    SmartData::Attribute<ECBase::ECDynArray<CCObject*>, SmartData::IndexedPointerMemberLookup, 0x1c> plotGivers;
    SmartData::Attribute<ECBase::ECDynArray<PlotTip*>, SmartData::IndexedPointerMemberLookup, 0x1c> plotDestinations;
    SmartData::Attribute<ECBase::ECDynArray<ConversationRecord*>, SmartData::IndexedPointerMemberLookup, 0x1c> conversations;
    LocString storyText;
    std::wstring storyPlot;
    int maxConversationRecords;
};

// FUNCTION: 0x006F7070
Journal::~Journal()
{
    ((ECBase::ECDynArray<void*>*)codexGroups.GetAddress_0xC())->DestroyAll(0);
    ((ECBase::ECDynArray<void*>*)plotDestinations.GetAddress_0xC())->DestroyAll(0);
    ((ECBase::ECDynArray<void*>*)completedPlots.GetAddress_0xC())->DestroyAll(0);
    ((ECBase::ECDynArray<void*>*)plotList.GetAddress_0xC())->DestroyAll(0);
    ((ECBase::ECDynArray<void*>*)plotGroups.GetAddress_0xC())->DestroyAll(0);
    ((ECBase::ECDynArray<unsigned int>*)plotGivers.GetAddress_0xC())->Clear(0);
    {
        std::wstring token(L"Journal");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int hash = tm->index.Hash(&token);
        tm->ClearObject(hash);
    }
    ((ECBase::ECDynArray<void*>*)conversations.GetAddress_0xC())->DestroyAll(0);
}
