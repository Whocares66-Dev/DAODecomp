
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// Candidate for 0x00524880 GUI::GUISystem::~GUISystem.

namespace Messages {
class MessageReceiver {
public:
    int unk4;
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
};
class Observer {
public:
    int observed[4];
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
    virtual ~MessageObserver();
};
}

namespace ECBase { template<class T> class ECHashParams; template<class K, class V, class P> class ECHashMap; }
namespace SmartData {
class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class A, class B, class C> class Attribute { public: ~Attribute(); };
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
class SubB {
public:
    virtual ~SubB();
    int unk4;
};
class AttrBase : public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public SubB {
public:
    virtual ~AttrBase();
};
class SmartObject : public Messages::MessageObserver, public AttrBase {
public:
    char pad[0x58 - 0x28];
    virtual ~SmartObject();
};

class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
class ECStringTag;


}

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};

template<class T> class _Tree {
public:
    void* erase(void* retIter, void* firstCont, void* firstNode, void* lastCont, void* lastNode);
};

template<class T> class vector {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

class IGUISystem : public SmartData::SmartObject {
public:
    virtual ~IGUISystem() {}
};

class ThingA {
public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual ~ThingA();
};

class ThingB {
public:
    virtual ~ThingB();
};

class DeletingMap {
public:
    int unk0;
    void* head;
    unsigned size;
    void DeleteAll();
    ~DeletingMap() {
        struct Iter { void* a; void* b; } it;
        void* first = *(void**)head;
        ((std::_Tree<int>*)this)->erase(&it, this, first, this, head);
        void* node = head;
        operator delete(node);
        head = 0;
        size = 0;
    }
};

namespace GUI {
class GUISystem : public IGUISystem {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    DeletingMap scenes;
    char pad64[8];
    std::vector<void*> cachedSceneIds;
    int pad7C;
    ThingA* unk80;
    SmartData::Attribute<SmartData::ECStringTag, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr84;
    char pad85[0xac - 0x85];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrAC;
    char padAD[0xbc - 0xad];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrBC;
    char padBD[0xcc - 0xbd];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrCC;
    char padCD[0xdc - 0xcd];
    ThingB* unkDC;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrE0;
    char padE1[0x104 - 0xe1];
    std::wstring name104;
    int pad120;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr124;
    virtual ~GUISystem();
};
}

// FUNCTION: 0x00524880
GUI::GUISystem::~GUISystem()
{
    scenes.DeleteAll();
    ThingA* a = unk80;
    if (a != 0) {
        delete a;
    }
    ThingB* b = unkDC;
    unk80 = 0;
    if (b != 0) {
        delete b;
    }
    unkDC = 0;
}

