#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
namespace ECBase { class ECString; }
class TlkString;
namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class A, class B, class C, class D> class Attribute;
template<> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[10];
    ~Attribute();
};
template<> class Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    unsigned int Get();
    int pad[13];
    ~Attribute();
};
}

class CCModule;
class CCArea;

class CClientExoApp {
public:
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;

struct VBase0 { virtual ~VBase0(); int pad[5]; };
namespace SmartData { class SmartObject : public Messages::MessageObserver { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); }; }

typedef SmartData::SmartObject VBase18;

namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData { class IAttribute; class NamedMemberLookup; template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> { public: virtual void FindMember(); }; }
typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> VBase34;
struct VBase38 { virtual void vf0(); int pad[13]; };
struct VBase70 { virtual void vf0(); };

class CCObject : public VBase0, public VBase18, public VBase34, public VBase38, public VBase70 {
public:
    virtual ~CCObject();
    CCArea* Area();
    void RemoveFromArea();
    char pad[0x440 - 0x74];
};

class CCModule {
public:
    void RemoveNamedSlot(void* name, int id);
};

struct Core {
    void VectorRemoveValue(void* value);
};

struct Stub {
    void* GetAddress_0xC();
};

class MapNoteList {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    static void* GetMapNotes();
};

class CCWayPoint : public CCObject {
public:
    virtual ~CCWayPoint();
    char pad0[0xc];
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mapNote;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> icon;
};

// FUNCTION: 0x007C4420
CCWayPoint::~CCWayPoint()
{
    if (Area() != 0) {
        RemoveFromArea();
    }
    CCModule* m = g_clientExoApp->GetModule();
    if (m != 0) {
        unsigned int v = ((SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this + 4))->Get();
        m->RemoveNamedSlot((char*)this + 0xb8, v);
    }
    CCWayPoint* local14;
    ((Core*)((Stub*)MapNoteList::GetMapNotes())->GetAddress_0xC())->VectorRemoveValue((void*)&(local14 = this));
    ((MapNoteList*)MapNoteList::GetMapNotes())->slot9();
}

