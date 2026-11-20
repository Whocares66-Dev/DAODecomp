// Candidate for 0x007185F0 GameModeGUI::~GameModeGUI.

namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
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
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};

class Observable {
public:
    virtual void G0();
    virtual void AddObserver(void* o);
    virtual void RemoveObserver(void* o);
    virtual void NotifyObservers(void* m);
    virtual ~Observable();
};
}

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }

namespace SmartData {
class NamedMemberLookup {}; class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void HasMember();
};

template<class T, class L, class S, class N> class Attribute : public IAttribute {
public:
    virtual void FindMember();
    ~Attribute();
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};

class TokenSub {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned int GetHash(std::wstring* name);
};

class TokenManager {
public:
    char pad0[4];
    TokenSub sub;
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
};
}

class GameMode : public SmartData::SmartObject {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    virtual bool AcceptData(void* data);
};

class GUISystem {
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
};

class CClientExoApp {
public:
    char pad0[0x158];
    GUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

// Stand-in for SmartData::Attribute<bool>: 0x10 bytes.
class SceneAttr {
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
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void SetValue(bool value);
    int pad[3];
    ~SceneAttr();
};

class GameModeGUI : public GameMode {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    int pad0[0x60 / 4];
    SceneAttr closeSceneCompletely;
    virtual ~GameModeGUI();
};

// FUNCTION: 0x007185F0
GameModeGUI::~GameModeGUI()
{
    g_clientExoApp->guiSystem->vf16();
    std::wstring name(L"SaveLoad");
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int h = tm->sub.GetHash(&name);
    tm->ClearObject(h);
}
