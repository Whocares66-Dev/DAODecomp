namespace std {
template <class T> class vector {
public:
    int pad[4];
};
template <> class vector<void*> {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IndexedPointerMemberLookup {};
class PointerMemberLookup {};
}
class ObjectIDMemberLookup {};

class VObj {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10(int x);
};

namespace SmartData {
template <class T, class L, class S, class N> class Attribute {
public:
    VObj* Get();
    ~Attribute();
    int pad[4];
};
}

namespace ECBase {
class unk_ptr;
template <class T> class ECDynArray {
public:
    void DestroyAll(char freeStorage);
};
class ECString {};
}

namespace GUI {
class HighlightInfo;
class DragData;
}

class Stub {
public:
    void* GetAddress_0xC();
};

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
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
    virtual ~MessageObserver();
};
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData { class IAttribute; class NamedMemberLookup {};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
} 
class Base20 {
public:
    virtual ~Base20();
    int pad[0xd];
};

class SmartObject : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public Base20 {
public:
    virtual ~SmartObject();
};

class IGUISystem : public SmartObject {
public:
    virtual ~IGUISystem();
};

namespace GUI {
class GUISystem : public IGUISystem {
public:
    virtual ~GUISystem();
    int pad[(0x138 - 0x58) / 4];
};

class DragonAgeGUISystem : public GUISystem {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~DragonAgeGUISystem();
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr138;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr148;
    int pad158;
    SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr15c;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr16c;
    int pad17c[6];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr194;
    SmartData::Attribute<GUI::DragData*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr1a4;
    SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr1b4;
    int pad1c4[4];
    std::vector<void*> fullScreenRing;
    std::vector<void*> fullScreens;
    unsigned int followerForGui;
    bool mainInterfaceOn;
    bool popupPending;
    bool dialogBoxUp;
    std::wstring str1fc;
    std::wstring str218;
    int pad234;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr238;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr248;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr258;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr268;
};
}

// FUNCTION: 0x00610B60
GUI::DragonAgeGUISystem::~DragonAgeGUISystem()
{
    ((ECBase::ECDynArray<ECBase::unk_ptr>*)((Stub*)&attr1b4)->GetAddress_0xC())->DestroyAll(0);
    VObj* p = attr1a4.Get();
    if (p != 0) {
        p->vf10(1);
    }
}



