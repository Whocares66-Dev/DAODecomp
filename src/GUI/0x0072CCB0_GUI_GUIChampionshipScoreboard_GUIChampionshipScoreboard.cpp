
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// The standalone headers reconstruct bases also supplied by MessageObserver.h.
namespace ReceiverDeclarations {
#include "Messages/MessageReceiver.h"
}
namespace ObserverDeclarations {
#include "Messages/Observer.h"
}
#include "Messages/MessageObserver.h"
// These two inherited slots have out-of-line implementations in this build.
// Consume their pure specifiers without adding instance storage.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
template <class T>
class ECDynArray {
public:
    ECDynArray();
    ~ECDynArray();
    void DestroyAll(bool freeStorage);
};
}

namespace GUI {
class ChampionshipScoreboardEntry;
}

namespace SmartData {
class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;

template <class A, class B, class C, class D>
class Attribute {
public:
    Attribute(const Attribute& other);
    ~Attribute();
    A* GetAddress_0xC();
};
}

namespace SmartData {
class NamedMemberLookup;

class AttrB {
public:
    virtual ~AttrB();
    int unk4;
};

template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public AttrB {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    int pad0[(0xC0 - 0x28) / 4];
    GUIScene(const GUIScene& other);
};

class GUIChampionshipScoreboard : public GUIScene {
public:
    GUIChampionshipScoreboard(const GUIChampionshipScoreboard& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIChampionshipScoreboard();
    SmartData::Attribute<ECBase::ECDynArray<ChampionshipScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUIChampionshipScoreboard_data;
    int pad1[(0xDC - 0xC4) / 4];
};
}

// FUNCTION: 0x0072CCB0
GUI::GUIChampionshipScoreboard::~GUIChampionshipScoreboard()
{
    GUIChampionshipScoreboard_data.GetAddress_0xC()->DestroyAll(false);
}

