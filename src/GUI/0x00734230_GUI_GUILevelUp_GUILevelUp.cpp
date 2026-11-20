namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int unk0;
    union {
        int buf[4];
        void* ptr;
    } storage;
    unsigned size;
    unsigned capacity;
};
}

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
class TokenRegistrar {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void Register(const std::wstring& name, unsigned id);
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned id, void* obj);
    int unk0;
    TokenRegistrar sub;
};
}

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad[1];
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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
};
}

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class IAttribute {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class AttrA {
public:
    virtual void* FindMember();
    virtual ~AttrA();
};
class AttrB {
public:
    virtual ~AttrB();
};
template<class Map, class Lookup, class Storage, class Notify> class Attribute : public AttrA, public AttrB {
public:
    virtual ~Attribute();
    virtual void* FindMember();
};
class SmartObject : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int>>, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> {
public:
    virtual void* GetClassInfo();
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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
};

class GUICharGenBase : public GUI::GUIScene {
public:
    GUICharGenBase(const std::wstring& name, int kind);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual void OnShow();
    virtual void Close();
};

class GUILevelUp : public GUI::GUICharGenBase {
public:
    GUILevelUp();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUILevelUp();
};
}

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
};

class CharGenSelectLevelupClassMessage;

// FUNCTION: 0x00734230
GUI::GUILevelUp::GUILevelUp()
    : GUICharGenBase(L"LevelUp", 8)
{
    SmartData::TokenManager* tm;
    {
        std::wstring b(L"GUILevelUp");
        tm = SmartData::TokenManager::Get();
        void* p = b.storage.ptr;
        if (b.capacity < 8) {
            p = &b.storage;
        }
        unsigned crc = Crc32Wide(p, b.size);
        tm->SetObject(crc, this);
        tm->sub.Register(b, crc);
    }
    {
        std::wstring c(L"CharGenSelectLevelupClassMessage");
        MessageFactoryRegistry::Get()->RegisterText<CharGenSelectLevelupClassMessage>(c);
    }
}
