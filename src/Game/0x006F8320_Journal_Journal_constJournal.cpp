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
template<class T> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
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
struct NamedMemberLookup {};
class IAttribute;

template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const Attribute& other);
    ~Attribute();
    int pad[7];
};
template<> class Attribute<JournalEntry*, PointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const Attribute& other) throw();
    ~Attribute();
    int pad[4];
};
template<> class Attribute<ChanterBoard*, PointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const Attribute& other) throw();
    ~Attribute();
    int pad[4];
};
template<> class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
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
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
class AttributeCore {
public:
    virtual ~AttributeCore();
    int pad[(0x38 - 4) / 4];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttributeCore {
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
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> plotList;
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> completedPlots;
    std::vector<unsigned int> orphans;
    SmartData::Attribute<ECBase::ECDynArray<PlotGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> plotGroups;
    SmartData::Attribute<ECBase::ECDynArray<CodexGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> codexGroups;
    SmartData::Attribute<JournalEntry*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> activePlot;
    SmartData::Attribute<ChanterBoard*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> chanterBoard;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> codexUpdated;
    std::vector<void*> plotGiverIds;
    PlotDestinationMap plotDestinationMap;
    SmartData::Attribute<ECBase::ECDynArray<CCObject*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> plotGivers;
    SmartData::Attribute<ECBase::ECDynArray<PlotTip*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> plotDestinations;
    SmartData::Attribute<ECBase::ECDynArray<ConversationRecord*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> conversations;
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
