// Constructs journal attributes, registers their names, and loads enabled codex groups.

namespace std {
struct wstring {
    int pad; union { wchar_t buf[8]; wchar_t* ptr; }; unsigned size, capacity;
    wstring(); wstring(const wchar_t*);
    wstring(const wstring& other);
    ~wstring();
};
template<class T> struct vector {
    int pad[4];
    vector(unsigned int);
    vector(const vector& other);
    void _Tidy() throw();
    ~vector() { ((vector<void*>*)this)->_Tidy(); }
    // Preserve the alias information that lets the original build reuse the input pointer slot.
    __declspec(noalias) void push_back(const T&);
};
}

class PlotDestinationMap {
public:
    PlotDestinationMap(std::vector<std::wstring>);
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
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned n) : std::vector<T>(n) {}
};
}

namespace SmartData {
struct IndexedPointerMemberLookup {};
struct PointerMemberLookup {};
struct NoMemberLookup {};
struct InternalStorage {};
class ObserverNotification {
public:
    virtual ~ObserverNotification();
    int pad[(0x38 - 4) / 4];
};
struct NamedMemberLookup {};
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); virtual int HasMember(unsigned); virtual void AddMember(unsigned,void*); virtual void RemoveMember(); virtual unsigned char SetMemberName(void*,unsigned); };

template<class T, class L, class S, class N> class Attribute {
public:
    Attribute(const T&);
    void* GetAddress_0xC();
    virtual void f0(); virtual ~Attribute(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void NotifyObservers();
    Attribute(const Attribute& other);
    int pad[6];
};
template<class T, class L, class S, class N> class Attribute<ECBase::ECDynArray<T>, L, S, N> {
public:
    Attribute(const std::vector<T>&);
    void* GetAddress_0xC();
    virtual void f0(); virtual ~Attribute(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void NotifyObservers();
    int pad[6];
};
template<> class Attribute<JournalEntry*, PointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(JournalEntry* const&) throw();
    Attribute(const Attribute& other) throw();
    ~Attribute();
    int pad[4];
};
template<> class Attribute<ChanterBoard*, PointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(ChanterBoard* const&) throw();
    Attribute(const Attribute& other) throw();
    ~Attribute();
    int pad[4];
};
template<> class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const bool&) throw();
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
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void FindMember();
    virtual ~Attribute();
    virtual void AddMember(unsigned, void*);
    virtual void RemoveMember();
    virtual unsigned char SetMemberName(void*, unsigned);
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual void RegisterClass();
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
    LocString(); LocString(unsigned);
    LocString(const LocString& o)
        : resolved(o.resolved), stringId(o.stringId), text(o.text),
          tlkFlag(o.tlkFlag), hasText(o.hasText), isLiteral(o.isLiteral) {}
    ~LocString() {}
};

class Journal : public SmartData::SmartObject {
public:
    Journal();
    Journal(const Journal& source);
    static int* StaticClassInfo();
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


unsigned int __cdecl Crc32Wide(void*, int);
class SetActiveQuestMessage;
class MessageFactoryRegistry { public: static MessageFactoryRegistry* Get(); template<class T> void RegisterText(std::wstring*); };
class Stub { public: void* GetAddress_0xC(); };
class C2DASource { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual int GetRowCount(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual bool GetIntByRowIndex(int,unsigned,int*); };
class GdaStore { public: C2DASource* FindTable(unsigned); };
class CRules { public: int pad; GdaStore* gdaStore; }; extern CRules* g_rules;
class CodexGroup : public SmartData::SmartObject {
public:
    CodexGroup(const LocString&, int);
    virtual ~CodexGroup();
    int pad[(200 - 0x58) / 4];
};
namespace SmartData { class TokenManager { public: static TokenManager* Get(); void SetObject(unsigned,void*); int pad; Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> inner; }; }

// FUNCTION: 0x006F6350
Journal::Journal() : plotList(std::vector<JournalEntry*>(0)), completedPlots(std::vector<JournalEntry*>(0)), orphans(0), plotGroups(std::vector<PlotGroup*>(0)), codexGroups(std::vector<CodexGroup*>(0)), activePlot((JournalEntry*)0), chanterBoard((ChanterBoard*)0), codexUpdated(false), plotGiverIds(0), plotDestinationMap(std::vector<std::wstring>(0)), plotGivers(std::vector<CCObject*>(0)), plotDestinations(std::vector<PlotTip*>(0)), conversations(std::vector<ConversationRecord*>(0)), maxConversationRecords(25) {
 if (*StaticClassInfo() == -1) { SmartData::SmartObject::RegisterClass(); RegisterMessageHandlers(); }
 { std::wstring name(L"SetActiveQuestMessage"); MessageFactoryRegistry::Get()->RegisterText<SetActiveQuestMessage>(&name); }
 { std::wstring name(L"PlotList"); unsigned key = Crc32Wide(name.capacity >= 8 ? name.ptr : (void*)name.buf, name.size); static_cast<SmartData::IAttribute*>(this)->AddMember(key, &plotList); static_cast<SmartData::IAttribute*>(this)->SetMemberName(&name,key); }
 { std::wstring name(L"CompletedPlots"); unsigned key = Crc32Wide(name.capacity >= 8 ? name.ptr : (void*)name.buf, name.size); static_cast<SmartData::IAttribute*>(this)->AddMember(key, &completedPlots); static_cast<SmartData::IAttribute*>(this)->SetMemberName(&name,key); }
 { std::wstring name(L"PlotGroups"); unsigned key = Crc32Wide(name.capacity >= 8 ? name.ptr : (void*)name.buf, name.size); static_cast<SmartData::IAttribute*>(this)->AddMember(key, &plotGroups); static_cast<SmartData::IAttribute*>(this)->SetMemberName(&name,key); }
 { std::wstring name(L"CodexGroups"); unsigned key = Crc32Wide(name.capacity >= 8 ? name.ptr : (void*)name.buf, name.size); static_cast<SmartData::IAttribute*>(this)->AddMember(key, &codexGroups); static_cast<SmartData::IAttribute*>(this)->SetMemberName(&name,key); }
 { std::wstring name(L"Conversations"); unsigned key = Crc32Wide(name.capacity >= 8 ? name.ptr : (void*)name.buf, name.size); static_cast<SmartData::IAttribute*>(this)->AddMember(key, &conversations); static_cast<SmartData::IAttribute*>(this)->SetMemberName(&name,key); }
 { std::wstring name(L"PlotGivers"); unsigned key = Crc32Wide(name.capacity >= 8 ? name.ptr : (void*)name.buf, name.size); static_cast<SmartData::IAttribute*>(this)->AddMember(key, &plotGivers); static_cast<SmartData::IAttribute*>(this)->SetMemberName(&name,key); }
 { std::wstring name(L"PlotDestinations"); unsigned key = Crc32Wide(name.capacity >= 8 ? name.ptr : (void*)name.buf, name.size); static_cast<SmartData::IAttribute*>(this)->AddMember(key, &plotDestinations); static_cast<SmartData::IAttribute*>(this)->SetMemberName(&name,key); }
 { std::wstring name(L"ActivePlot"); unsigned key = Crc32Wide(name.capacity >= 8 ? name.ptr : (void*)name.buf, name.size); static_cast<SmartData::IAttribute*>(this)->AddMember(key, &activePlot); static_cast<SmartData::IAttribute*>(this)->SetMemberName(&name,key); }
 { std::wstring name(L"ChanterBoard"); unsigned key = Crc32Wide(name.capacity >= 8 ? name.ptr : (void*)name.buf, name.size); static_cast<SmartData::IAttribute*>(this)->AddMember(key, &chanterBoard); static_cast<SmartData::IAttribute*>(this)->SetMemberName(&name,key); }
 { std::wstring name(L"CodexUpdated"); unsigned key = Crc32Wide(name.capacity >= 8 ? name.ptr : (void*)name.buf, name.size); static_cast<SmartData::IAttribute*>(this)->AddMember(key, &codexUpdated); static_cast<SmartData::IAttribute*>(this)->SetMemberName(&name,key); }
 { std::wstring name(L"Journal"); SmartData::TokenManager* t = SmartData::TokenManager::Get(); unsigned key = Crc32Wide(name.capacity >= 8 ? name.ptr : (void*)name.buf, name.size); t->SetObject(key,this); static_cast<SmartData::IAttribute*>(&t->inner)->SetMemberName(&name,key); }
 C2DASource* table = g_rules->gdaStore->FindTable(0x6c);
 if (table) {
     std::vector<CodexGroup*>* groups =
         (std::vector<CodexGroup*>*)codexGroups.GetAddress_0xC();
     int n = table->GetRowCount();
     for (int i = 0; i < n; ++i) {
         int enabled, id;
         bool a = table->GetIntByRowIndex(i, 0xeb84ee4d, &enabled);
         a &= table->GetIntByRowIndex(i, 0xa4227c06, &id);
         if (a && enabled) {
             CodexGroup* g = new CodexGroup(LocString(id), i);
             groups->push_back(g);
         }
     }
     codexGroups.NotifyObservers();
 }
}
