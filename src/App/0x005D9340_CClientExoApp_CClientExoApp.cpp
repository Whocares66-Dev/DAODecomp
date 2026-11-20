// Candidate for 0x005D9340 CClientExoApp::~CClientExoApp.

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
struct IndexedPointerMemberLookup {};
struct NamedMemberLookup {};
}

namespace ECBase {
template<class T> class ECDynArray { public: void DeleteAll(bool freeStorage); };
class ECString;
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

namespace SmartData {
template<class T> struct AttrSize { enum { value = 16 }; };
template<class T> struct AttrSize<ECBase::ECDynArray<T> > { enum { value = 0x1c }; };
template<> struct AttrSize<ECBase::ECString> { enum { value = 0x30 }; };

template<class T, class L, class S, class O> class Attribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    void* GetAddress_0xC();
    ~Attribute();
    char pad[AttrSize<T>::value - 4];
};
}

namespace std {
template<class T> class vector {
public:
    int pad[4];
    ~vector();
};
template<> class vector<void*> {
public:
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class CKeyboardLCD {
public:
    ~CKeyboardLCD();
    int pad[0xc];
};

class SaveGame {
public:
    ~SaveGame();
};

void __cdecl operator_delete(void* p);

namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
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

namespace SmartData {
class IAttribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
class AttrHashBase2 {
public:
    virtual ~AttrHashBase2();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrHashBase2 {
public:
    virtual void* GetOwner();
    virtual ~SmartObject();
    char pad[0x58 - 0x24];
};
}

class CClientExoApp : public SmartData::SmartObject {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    SmartData::Attribute<ECBase::ECDynArray<void*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr74;
    std::wstring str_a4;
    int padA4[6];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> pausedFlag;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> secondPausedFlag;
    int padF8[9];
    CKeyboardLCD keyboard;
    SaveGame* saveGame;
    int pad150[39];
    std::vector<std::wstring> v1ec;
    int pad1fc[7];
    std::wstring str218;
    std::wstring str234;
    int pad250[2];
    std::vector<std::wstring> v258;
    std::vector<std::wstring> v268;
    std::vector<std::wstring> v278;
    std::vector<std::wstring> v288;
    int pad298;
    std::wstring str29c;
    int pad2b8;
    int timeScale[8];
    std::vector<void*> timeScaleHolds;
};

// FUNCTION: 0x005D9340
CClientExoApp::~CClientExoApp()
{
    ((ECBase::ECDynArray<void*>*)attr58.GetAddress_0xC())->DeleteAll(false);
    attr58.vf9();
    SaveGame* sg = saveGame;
    if (sg != 0) {
        sg->~SaveGame();
        operator_delete(sg);
        saveGame = 0;
    }
}


