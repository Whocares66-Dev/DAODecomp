// Candidate for 0x006F7070 Journal::~Journal.

// The headers describe different parts of the observer and container interfaces.
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}
#define std ObserverStorage
#define Observer StandaloneObserver
#include "Messages/Observer.h"
#undef Observer
#undef std

#include "CNetLayerSessionListEntry.h"
#include <windows.h>
#include <new>
#define std PlotMapStorage
#define ECBase PlotMapBase
#include "PlotDestinationMap.h"
#undef ECBase
#undef std
#undef GetClassInfo
#undef RegisterClass

#define Messages ObservableMessages
#include "Messages/Observable.h"
#undef Messages
#define _VECTOR_
#include "Messages/MessageObserver.h"
#undef _VECTOR_

namespace ECBase {
template<> class ECDynArray<void*> : public ECDynArray<char*> {
public:
    void DestroyAll(char freeStorage);
};
}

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
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

class Journal : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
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



