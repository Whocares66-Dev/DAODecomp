// Candidate for 0x006F8320 Journal::Journal(const Journal&).

namespace std {
struct wstring {
    int pad[7];
    wstring(const wstring& other);
    ~wstring();
};
template<class T> struct vector {
    int pad[4];
    vector(const vector& other);
    ~vector();
};
}

class PlotDestinationMap {
public:
    PlotDestinationMap(const PlotDestinationMap& source);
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
    int pad[4];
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
    Attribute(const Attribute& other);
    ~Attribute();
    int pad[Size / 4];
};
template<> class Attribute<JournalEntry*, PointerMemberLookup, 0x10> {
public:
    Attribute(const Attribute& other) throw();
    ~Attribute();
    int pad[4];
};
template<> class Attribute<ChanterBoard*, PointerMemberLookup, 0x10> {
public:
    Attribute(const Attribute& other) throw();
    ~Attribute();
    int pad[4];
};
template<> class Attribute<bool, NoMemberLookup, 0x10> {
public:
    Attribute(const Attribute& other) throw();
    ~Attribute();
    int pad[4];
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad;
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
    virtual void RegisterClass();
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
    SmartObject(void* unused);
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
    LocString(const LocString& o)
        : resolved(o.resolved), stringId(o.stringId), text(o.text),
          tlkFlag(o.tlkFlag), hasText(o.hasText), isLiteral(o.isLiteral) {}
    ~LocString();
};

class Journal : public SmartData::SmartObject {
public:
    Journal(const Journal& source);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~Journal();
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry*>, SmartData::IndexedPointerMemberLookup, 0x1c> plotList;
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry*>, SmartData::IndexedPointerMemberLookup, 0x1c> completedPlots;
    std::vector<unsigned int> orphans;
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

// FUNCTION: 0x006F8320
Journal::Journal(const Journal& source)
    : SmartData::SmartObject((void*)&source),
      plotList(source.plotList),
      completedPlots(source.completedPlots),
      orphans(source.orphans),
      plotGroups(source.plotGroups),
      codexGroups(source.codexGroups),
      activePlot(source.activePlot),
      chanterBoard(source.chanterBoard),
      codexUpdated(source.codexUpdated),
      plotGiverIds(source.plotGiverIds),
      plotDestinationMap(source.plotDestinationMap),
      plotGivers(source.plotGivers),
      plotDestinations(source.plotDestinations),
      conversations(source.conversations),
      storyText(source.storyText),
      storyPlot(source.storyPlot),
      maxConversationRecords(source.maxConversationRecords)
{
}
