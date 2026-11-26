#include <vector>
template<> void std::vector<void*>::_Tidy() throw();
// Candidate for 0x006F7070 Journal::~Journal.

// The headers describe different parts of the observer and container interfaces.
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"

#include "CNetLayerSessionListEntry.h"
#include <windows.h>
#include <new>
#include "PlotDestinationMap.h"
#undef GetClassInfo
#undef RegisterClass

#include "Messages/Observable.h"
#include "Messages/MessageObserver.h"

#include "Messages/Private/ObserverArray.h"


class JournalEntry;
class PlotGroup;
class CodexGroup;
class CCObject;
class PlotTip;
class ConversationRecord;
class ChanterBoard;

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}

namespace SmartData {
struct IndexedPointerMemberLookup {};
struct PointerMemberLookup {};
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
struct NamedMemberLookup {};
class IAttribute;

template<class T, class L, class S = InternalStorage, class N = ObserverNotification> class Attribute {
public:
    void* GetAddress_0xC();
    ~Attribute();
    int pad[7];
};
template<> class Attribute<JournalEntry*, PointerMemberLookup> {
public:
    ~Attribute();
    int pad[4];
};
template<> class Attribute<ChanterBoard*, PointerMemberLookup> {
public:
    ~Attribute();
    int pad[4];
};
template<> class Attribute<bool, NoMemberLookup> {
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
    virtual unsigned int Hash(const ECBase::ECString* s);
};
class TokenManager {
public:
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
    int unk0;
    TokenIndex index;
};
}

namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup> { public: virtual void FindMember(); virtual ~Attribute(); };
class AttributeCore {
public:
    virtual ~AttributeCore();
    int pad[(0x38 - 4) / 4];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup>, public AttributeCore {
public:
    virtual ~SmartObject();
};
}

struct LocString {
    unsigned char resolved;
    unsigned stringId;
    ECBase::ECString text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

class Journal : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~Journal();
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry*>, SmartData::IndexedPointerMemberLookup> plotList;
    SmartData::Attribute<ECBase::ECDynArray<JournalEntry*>, SmartData::IndexedPointerMemberLookup> completedPlots;
    std::vector<void*> orphans;
    SmartData::Attribute<ECBase::ECDynArray<PlotGroup*>, SmartData::IndexedPointerMemberLookup> plotGroups;
    SmartData::Attribute<ECBase::ECDynArray<CodexGroup*>, SmartData::IndexedPointerMemberLookup> codexGroups;
    SmartData::Attribute<JournalEntry*, SmartData::PointerMemberLookup> activePlot;
    SmartData::Attribute<ChanterBoard*, SmartData::PointerMemberLookup> chanterBoard;
    SmartData::Attribute<bool, SmartData::NoMemberLookup> codexUpdated;
    std::vector<void*> plotGiverIds;
    PlotDestinationMap plotDestinationMap;
    SmartData::Attribute<ECBase::ECDynArray<CCObject*>, SmartData::IndexedPointerMemberLookup> plotGivers;
    SmartData::Attribute<ECBase::ECDynArray<PlotTip*>, SmartData::IndexedPointerMemberLookup> plotDestinations;
    SmartData::Attribute<ECBase::ECDynArray<ConversationRecord*>, SmartData::IndexedPointerMemberLookup> conversations;
    LocString storyText;
    ECBase::ECString storyPlot;
    int maxConversationRecords;
};

struct JournalTokenStorage {
    unsigned words[sizeof(ECBase::ECString) / sizeof(unsigned)];
    __forceinline explicit JournalTokenStorage(const wchar_t* s) {
        reinterpret_cast<ECBase::ECString*>(words)->ECBase::ECString::ECString(s);
    }
    __forceinline ~JournalTokenStorage() {
        reinterpret_cast<ECBase::ECString*>(words)->~ECString();
    }
    __forceinline const ECBase::ECString* ptr() const {
        return reinterpret_cast<const ECBase::ECString*>(words);
    }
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
        JournalTokenStorage token(L"Journal");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int hash = tm->index.Hash(token.ptr());
        tm->ClearObject(hash);
    }
    ((ECBase::ECDynArray<void*>*)conversations.GetAddress_0xC())->DestroyAll(0);
}



